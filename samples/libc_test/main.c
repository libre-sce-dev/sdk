/* Copyright (C) 2026 John Törnblom

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, see
<http://www.gnu.org/licenses/>.  */

// Tests the parts of libc that rely on how libkernel behaves, which can only be
// tested on a console. The name of each test is written before it runs, without
// using stdio, so if this hangs or crashes, the last line tells where.

#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <fenv.h>
#include <link.h>
#include <locale.h>
#include <math.h>
#include <pthread.h>
#include <regex.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>

#include <sys/random.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define NB_THREADS 8

int __cxa_thread_atexit(void (*fn)(void*), void *arg, void *dso);
extern void *__dso_handle;

// A static program does not have this one.
extern const char _DYNAMIC[] __attribute__((weak, visibility("hidden")));
extern int sceSysmoduleLoadModuleInternal(unsigned int id) __attribute__((weak));

// The second one needs more alignment than the first, which it also asks of the
// memory with the initial values.
static _Thread_local long tls_data = 0x1234567890;
static _Thread_local char tls_zero[32] __attribute__((aligned(32)));

static int failed;
static int dtor_order;
static char path[1024];


static void
print(const char *s) {
  write(STDOUT_FILENO, s, strlen(s));
}


static void
run(const char *name, int (*test)(void)) {
  int err;

  print("test ");
  print(name);
  print(" ... ");
  errno = 0;
  if((err=test())) {
    char buf[64];

    snprintf(buf, sizeof(buf), "FAILED at line %d, errno %d\n", err, errno);
    print(buf);
    failed++;
  } else {
    print("ok\n");
  }
}

#define CHECK(cond) do { if(!(cond)) { return __LINE__; } } while(0)


static void*
malloc_thread(void *arg) {
  unsigned int seed = (unsigned int)(long)arg;
  char *ptrs[64] = {0};

  for(int i=0; i<20000; i++) {
    int n = rand_r(&seed) % 64;

    if(ptrs[n]) {
      if(ptrs[n][0] != (char)n) {
        return (void*)1;
      }
      free(ptrs[n]);
      ptrs[n] = 0;
    } else {
      if(!(ptrs[n]=malloc(1 + rand_r(&seed) % 4000))) {
        return (void*)1;
      }
      ptrs[n][0] = n;
    }
  }
  for(int i=0; i<64; i++) {
    free(ptrs[i]);
  }

  return 0;
}


// The first test, so that the first calls to malloc() are made by threads.
static int
test_malloc_threads(void) {
  pthread_t threads[NB_THREADS];
  void *ret;

  for(long i=0; i<NB_THREADS; i++) {
    CHECK(!pthread_create(&threads[i], 0, malloc_thread, (void*)(i + 1)));
  }
  for(int i=0; i<NB_THREADS; i++) {
    CHECK(!pthread_join(threads[i], &ret));
    CHECK(!ret);
  }

  return 0;
}


// Stdio unlocks a file through pthread_cleanup_pop(), so if that does not
// work, the second call hangs.
static int
test_stdio_lock(void) {
  CHECK(printf("first, ") > 0);
  CHECK(printf("second, ") > 0);
  CHECK(!fflush(stdout));
  CHECK(fprintf(stderr, "stderr, ") > 0);

  return 0;
}


static int
test_stdio_arguments(void) {
  char buf[8] = "text";
  FILE *f;

  CHECK(f=fmemopen(buf, sizeof(buf), "r"));
  CHECK(putc('x', f) == EOF);
  CHECK(!fclose(f));
  CHECK(!strcmp(buf, "text"));

  CHECK(f=fopen("/dev/null", "w"));
  CHECK(setvbuf(f, 0, _IOFBF, (size_t)1 << 32));
  CHECK(!fclose(f));

  return 0;
}


static int stdio_room;


// Takes stdio_room bytes, and then fails.
static int
stdio_write(void *arg, const char *buf, int size) {
  int n = size < stdio_room ? size : stdio_room;

  if(!n) {
    errno = EAGAIN;
    return -1;
  }
  stdio_room -= n;

  return n;
}


// What could not be written stays in the buffer, which must not overflow.
static int
test_stdio_error(void) {
  static struct {
    char buf[64];
    char after[64];
  } mem;
  FILE *f;

  CHECK(f=fwopen(0, stdio_write));
  CHECK(!setvbuf(f, mem.buf, _IOLBF, sizeof(mem.buf)));
  for(int i=0; i<40; i++) {
    CHECK(putc('a', f) == 'a');
  }
  stdio_room = 8;
  CHECK(fflush(f) == EOF);
  for(int i=0; i<64; i++) {
    putc('b', f);
  }
  for(int i=0; i<sizeof(mem.after); i++) {
    CHECK(!mem.after[i]);
  }
  CHECK(!memcmp(mem.buf, "aaaaaaaa", 8) && mem.buf[31] == 'a');
  stdio_room = 1000;
  CHECK(!fclose(f));

  return 0;
}


static int
test_malloc_large(void) {
  size_t size = 1 << 20;
  char buf[64];
  char *ptr;

  while(size < ((size_t)8 << 30) && (ptr=malloc(size))) {
    ptr[0] = 1;
    ptr[size-1] = 1;
    free(ptr);
    size *= 2;
  }
  snprintf(buf, sizeof(buf), "largest %zu MiB, ", (size / 2) >> 20);
  print(buf);
  CHECK(size > (1 << 20));

  return 0;
}


// The compiler takes for granted that memory from C++'s new has this alignment.
static int
test_malloc_alignment(void) {
  void *ptrs[1000];

  for(int i=0; i<1000; i++) {
    CHECK((ptrs[i]=malloc(17 + i)));
    CHECK(!((uintptr_t)ptrs[i] % 32));
    CHECK((ptrs[i]=realloc(ptrs[i], 17 + 2 * i)));
    CHECK(!((uintptr_t)ptrs[i] % 32));
  }
  for(int i=0; i<1000; i++) {
    free(ptrs[i]);
    CHECK((ptrs[i]=calloc(1, 17 + i)));
    CHECK(!((uintptr_t)ptrs[i] % 32));
  }
  for(int i=0; i<1000; i++) {
    free(ptrs[i]);
  }

  return 0;
}


static int
test_malloc_reuse(void) {
  // far more than there is memory, unless it is given back
  for(int i=0; i<2000; i++) {
    char *ptr = malloc(16 << 20);

    CHECK(ptr);
    memset(ptr, i, 1 << 16);
    free(ptr);
  }

  return 0;
}


static int
test_environment(void) {
  CHECK(getprogname());
  CHECK(!setenv("LIBC_TEST", "1", 1));
  CHECK(getenv("LIBC_TEST"));
  CHECK(!unsetenv("LIBC_TEST"));
  CHECK(!getenv("LIBC_TEST"));

  return 0;
}


static int
test_files(void) {
  struct stat st;
  char line[64];
  FILE *f;
  int fd;

  CHECK((f=tmpfile()));
  for(int i=0; i<10000; i++) {
    CHECK(fprintf(f, "line %05d\n", i) == 11);
  }
  CHECK(!fflush(f));
  CHECK(!fstat(fileno(f), &st));
  CHECK(st.st_size == 110000);
  CHECK(!fseek(f, 11 * 1234, SEEK_SET));
  CHECK(fgets(line, sizeof(line), f));
  CHECK(!strcmp(line, "line 01234\n"));
  CHECK(!fclose(f));

  CHECK(tmpnam(path));
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(write(fd, "a", 1) == 1);
  CHECK(!fdatasync(fd));
  CHECK(!close(fd));
  CHECK((f=fopen(path, "we")));
  CHECK((f=freopen(path, "re", f)));
  CHECK(fcntl(fileno(f), F_GETFD) & FD_CLOEXEC);
  CHECK(!fclose(f));
  CHECK(!unlink(path));

  return 0;
}


static int
test_directory(void) {
  struct dirent *e;
  struct stat st;
  char buf[100];
  int found = 0;
  char *end;
  DIR *dir;
  int fd;

  CHECK(tmpnam(path));
  CHECK((fd=open(path, O_CREAT | O_EXCL | O_RDWR, 0600)) >= 0);
  CHECK(!close(fd));
  CHECK((end=strrchr(path, '/')));
  *end = 0;
  CHECK((dir=opendir(path)));
  CHECK(!fstat(dirfd(dir), &st));
  snprintf(buf, sizeof(buf), "blocks of %d bytes, ", (int)st.st_blksize);
  print(buf);
  errno = 0;
  while((e=readdir(dir))) {
    if(!strcmp(e->d_name, end + 1)) {
      found = 1;
    }
  }
  CHECK(!errno);
  CHECK(!closedir(dir));
  *end = '/';
  CHECK(!unlink(path));
  CHECK(found);

  return 0;
}


static void
on_thread_exit(void *arg) {
  dtor_order = dtor_order * 10 + (int)(long)arg;
}


static void*
dtor_thread(void *arg) {
  __cxa_thread_atexit(on_thread_exit, (void*)1, &__dso_handle);
  __cxa_thread_atexit(on_thread_exit, (void*)2, &__dso_handle);

  return 0;
}


// The destructors of variables that are thread_local in C++.
static int
test_thread_local(void) {
  pthread_t thread;

  CHECK(!pthread_create(&thread, 0, dtor_thread, 0));
  CHECK(!pthread_join(thread, 0));
  CHECK(dtor_order == 21);

  return 0;
}


static void*
check_tls(void *arg) {
  if(tls_data != 0x1234567890 || (uintptr_t)tls_zero % 32) {
    return 0;
  }
  for(int i=0; i<sizeof(tls_zero); i++) {
    if(tls_zero[i]) {
      return 0;
    }
  }

  // other threads are not to see these
  tls_data = 1;
  memset(tls_zero, 1, sizeof(tls_zero));

  return arg;
}


static int
test_thread_local_init(void) {
  pthread_t thread;
  void *res;

  CHECK(check_tls(&failed));
  CHECK(!pthread_create(&thread, 0, check_tls, &failed));
  CHECK(!pthread_join(thread, &res));
  CHECK(res == &failed);

  return 0;
}


static int
test_locale(void) {
  wchar_t wcs[8];

  CHECK(sizeof(wchar_t) == 4);
  CHECK(setlocale(LC_ALL, "C.UTF-8"));
  CHECK(mbstowcs(wcs, "a\xe2\x82\xac", 8) == 2);
  CHECK(wcs[1] == 0x20ac);

  return 0;
}


static int
test_setjmp(void) {
  volatile int count = 0;
  jmp_buf env;

  if(setjmp(env) < 3) {
    count++;
    longjmp(env, count);
  }
  CHECK(count == 3);

  return 0;
}


// Compare the time printed here with the clock of the console.
static int
test_time(void) {
  time_t now = time(0);
  struct timespec ts;
  char buf[128];
  struct tm tm;

  CHECK(now > 0);
  CHECK(timespec_get(&ts, TIME_UTC) == TIME_UTC);
  CHECK(ts.tv_sec - now < 2);
  CHECK(localtime_r(&now, &tm));
  CHECK(strftime(buf, sizeof(buf), "%F %T UTC%z (%Z), ", &tm));
  print(buf);
  CHECK(mktime(&tm) == now);

  // half a year apart, to see daylight saving time
  now += 182 * 86400;
  CHECK(localtime_r(&now, &tm));
  CHECK(strftime(buf, sizeof(buf), "in half a year UTC%z, ", &tm));
  print(buf);

  return 0;
}


static volatile int timer_calls;


static void
on_timer(union sigval val) {
  timer_calls += val.sival_int;
}


static int
test_timer(void) {
  struct itimerspec its = {.it_value = {.tv_nsec = 20000000}};
  struct timespec timeout = {.tv_sec = 5};
  struct sigevent sev = {0};
  sigset_t set, old;
  timer_t timer;
  int sig;

  // a signal
  sigemptyset(&set);
  sigaddset(&set, SIGUSR1);
  CHECK(!pthread_sigmask(SIG_BLOCK, &set, &old));
  sev.sigev_notify = SIGEV_SIGNAL;
  sev.sigev_signo = SIGUSR1;
  CHECK(!timer_create(CLOCK_MONOTONIC, &sev, &timer));
  CHECK(!timer_settime(timer, 0, &its, 0));
  sig = sigtimedwait(&set, 0, &timeout);
  CHECK(sig == SIGUSR1);
  CHECK(!timer_delete(timer));
  CHECK(!pthread_sigmask(SIG_SETMASK, &old, 0));

  // a function in a thread, more than once
  sev.sigev_notify = SIGEV_THREAD;
  sev.sigev_notify_function = on_timer;
  sev.sigev_value.sival_int = 2;
  its.it_interval = its.it_value;
  CHECK(!timer_create(CLOCK_MONOTONIC, &sev, &timer));
  CHECK(!timer_settime(timer, 0, &its, 0));
  for(int i=0; i<500 && timer_calls<6; i++) {
    usleep(10000);
  }
  CHECK(timer_calls >= 6);
  CHECK(!timer_gettime(timer, &its));
  CHECK(its.it_interval.tv_nsec == 20000000);
  CHECK(!timer_delete(timer));

  return 0;
}


static int
test_random(void) {
  unsigned int a = arc4random();
  unsigned int b = arc4random();
  unsigned int c = arc4random();

  CHECK(a != b || b != c);

  // more than the kernel gives at once
  unsigned char buf[1000] = {0};
  int zeros = 0;

  CHECK(getentropy(buf, 257) == -1 && errno == EIO);
  CHECK(!getentropy(buf, 256));
  CHECK(getrandom(buf, sizeof(buf), 0) == sizeof(buf));
  for(int i=0; i<sizeof(buf); i++) {
    zeros += !buf[i];
  }
  CHECK(zeros < 50);

  return 0;
}


int main(void);


static int
test_regex(void) {
  regex_t re;

  // characters above 255 are kept apart from the others
  CHECK(!regcomp(&re, "^[ab\u0151]$", REG_EXTENDED));
  CHECK(!regexec(&re, "a", 0, 0, 0));
  CHECK(!regexec(&re, "\u0151", 0, 0, 0));
  CHECK(regexec(&re, "c", 0, 0, 0) == REG_NOMATCH);
  regfree(&re);

  return 0;
}


static int
test_math(void) {
  // not known to the compiler, so that it has to call the functions
  volatile double one = 1, tiny = 0x1p-30;

  CHECK(sin(one) == 0x1.aed548f090ceep-1);
  CHECK(pow(one + one, 0.5) == 0x1.6a09e667f3bcdp+0);
  CHECK(fma(one + tiny, one - tiny, -one) == -0x1p-60);

  CHECK(powf(0x1.ffffeep-1f * one, -0x1p27f) < INFINITY);
  CHECK(hypotl(0x1p-16440L * one, 0x1p-16440L * one) > 0x1p-16440L);

  CHECK(!fesetround(FE_UPWARD));
  CHECK(rint(one + tiny) == 2);
  CHECK(!fesetround(FE_TONEAREST));
  CHECK(rint(one + tiny) == 1);

  return 0;
}


// Whether the table for unwinding has the function at the given address.
static int
has_unwind_entry(const char *hdr, size_t size, uintptr_t func) {
  const int32_t *table = (const int32_t*)(hdr + 12);
  uint32_t count;

  // version 1, with the encodings that linkers use
  if(size < 12 || memcmp(hdr, "\x01\x1b\x03\x3b", 4)) {
    return 0;
  }
  memcpy(&count, hdr + 8, sizeof(count));
  for(uint32_t i=0; i<count && 12 + (i + 1)*8 <= size; i++) {
    if((uintptr_t)hdr + table[i*2] == func) {
      return 1;
    }
  }

  return 0;
}


static int
find_main(struct dl_phdr_info *info, size_t size, void *arg) {
  int has_entry = 0;
  int has_main = 0;

  for(int i=0; i<info->dlpi_phnum; i++) {
    const Elf_Phdr *ph = &info->dlpi_phdr[i];
    uintptr_t addr = info->dlpi_addr + ph->p_vaddr;

    if(ph->p_type == PT_LOAD && (uintptr_t)main >= addr &&
       (uintptr_t)main - addr < ph->p_memsz) {
      has_main = 1;
    }
    if(ph->p_type == PT_GNU_EH_FRAME) {
      has_entry |= has_unwind_entry((const char*)addr, ph->p_memsz,
                                    (uintptr_t)main);
    }
  }

  return has_main ? 1 + has_entry : 0;
}


// C++ exceptions depend on dl_iterate_phdr().
static int
test_unwind_table(void) {
  CHECK(dl_iterate_phdr(find_main, 0) == 2);

  return 0;
}


static int
test_modules(void) {
  Dl_info info, data_info;
  void *handle;

  CHECK(dladdr(main, &info));
  CHECK(info.dli_fname && *info.dli_fname);
  CHECK(info.dli_fbase && info.dli_fbase <= (void*)main);
  print(info.dli_fname);
  print(", ");

  // data is in the same module, but the stack is in none
  CHECK(dladdr(path, &data_info));
  CHECK(data_info.dli_fbase == info.dli_fbase);
  CHECK(!dladdr(&info, &data_info));
  CHECK(dlerror());

  if(!_DYNAMIC) {
    print("no libraries in a static program, ");
    return 0;
  }

  // the startup code loads system modules with this one
  CHECK(sceSysmoduleLoadModuleInternal);

  CHECK(!dlopen("does_not_exist.sprx", RTLD_LAZY));
  CHECK(dlerror());
  CHECK((handle=dlopen("libSceRandom.sprx", RTLD_LAZY)));
  CHECK(dlsym(handle, "sceRandomGetRandomNumber"));
  CHECK(!dlclose(handle));

  return 0;
}


// Not all processes may fork.
static int
test_fork(void) {
  unsigned int num;
  int fds[2];
  int status;
  pid_t pid;

  arc4random();
  CHECK(!pipe(fds));
  if((pid=fork()) < 0) {
    print("not allowed, ");
    return 0;
  }
  if(!pid) {
    void *ptr = malloc(100);
    unsigned int num = arc4random();

    // the parent is to get other random numbers than its child
    write(fds[1], &num, sizeof(num));
    _exit(ptr ? 42 : 1);
  }
  CHECK(waitpid(pid, &status, 0) == pid);
  CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 42);
  CHECK(read(fds[0], &num, sizeof(num)) == sizeof(num));
  CHECK(num != arc4random());
  close(fds[0]);
  close(fds[1]);

  return 0;
}


static void
on_exit(void) {
  print("test atexit ... ok\n");
}


int
main(void) {
  print("libc_test\n");
  // first, as malloc() has such variables too
  run("thread_local initial values", test_thread_local_init);
  run("malloc in threads", test_malloc_threads);
  run("stdio locks", test_stdio_lock);
  run("stdio errors", test_stdio_error);
  run("stdio arguments", test_stdio_arguments);
  run("large malloc", test_malloc_large);
  run("malloc and free", test_malloc_reuse);
  run("malloc alignment", test_malloc_alignment);
  run("environment", test_environment);
  run("files", test_files);
  run("directory", test_directory);
  run("thread_local", test_thread_local);
  run("locale", test_locale);
  run("setjmp", test_setjmp);
  run("time", test_time);
  run("timer", test_timer);
  run("random", test_random);
  run("regex", test_regex);
  run("math", test_math);
  run("unwind table", test_unwind_table);
  run("modules", test_modules);
  run("fork", test_fork);
  atexit(on_exit);
  printf("%d failed; atexit and a flushed stdout should follow\n", failed);

  // not flushed here, exit() has to do that
  printf("test stdout flush ... ok\n");

  return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
