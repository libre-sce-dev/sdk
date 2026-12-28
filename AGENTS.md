# Working on the LibreSCE SDK

Guidance for AI agents, and for anyone else who changes the SDK. Read `README.md`
too: its rules for issues and pull requests apply to work done with AI tools.

## Design goals
1. **Stay as close as possible to upstream FreeBSD.** Prefer FreeBSD's own code to
   code of our own. If something in `sce/` can be replaced with FreeBSD code, that is
   an improvement.
2. **Guard every change to upstream code** with `__SCE__` (both consoles),
   `__ORBIS__` (PS4) or `__PROSPERO__` (PS5), and keep the original code in place.
3. **Keep changes minimal**, both to upstream code and in general. Solve one problem
   at a time, and do not clean up unrelated code on the way.
4. **Keep it simple and easy to read**, makefiles included.
5. **Fix the cause, not the symptom.** If the cause is out of reach, e.g. in the
   kernel, say so instead of adding a workaround that works only some of the time.

## Layout
| Path | Contents |
|---|---|
| `crt/` | Startup code; one `crt1.c` for dynamic and static programs |
| `include/` | FreeBSD headers |
| `libc/` | `libc.a`, for all programs |
| `libm/` | `libm.a`, for all programs |
| `libexecinfo/` | `libexecinfo.a` with `backtrace()`, for programs linked with `-lexecinfo` |
| `libkernel/` | `libkernel.a` with libthr, for static programs only |
| `stubs/` | Stubs to link with the libraries of the consoles, made by `genstub.py` |
| `host/` | Compiler wrappers, linker scripts, and tools to package and deploy |
| `samples/` | Examples; `libc_test` and `libc_sys_test` are the test suites |

- `freebsd-11.4/` is the base. `freebsd-13.1/` is only for what 11.4 lacks.
- `sce/` has our own code. Keep it out of the `freebsd-*` folders.
- FreeBSD files keep their upstream path, so that they are easy to compare.
- The sources of libc are listed in `libc/sources.mk`; add new files there. The
  makefiles of libm and libkernel find their sources by themselves.
- iconv and libc++ are left out on purpose; they come from pacbrew. The SDK alone
  can therefore not build most C++ programs.

## Changing upstream code
Try these in order, and stop at the first that works:
1. Use the file unchanged.
2. Map a private name in `include/sce_private.h` (of libc or libkernel), which is
   included before every FreeBSD source.
3. Set a flag or include a header for that one file, see the end of `libc/Makefile`.
4. Change the source, inside a guard:

```c
#ifdef __SCE__
	ret = __sys_fork();
#else
	ret = syscall(SYS_fork);
#endif
```

Warnings are turned off for FreeBSD code. Our own code is built with `-Wall -Werror`.

## Style
- FreeBSD files: keep the style of the file.
- Our own C code: indent with 2 spaces, write `if(x)`, put the return type on its own
  line, and leave two blank lines between functions.
- New files start with the GPLv3+ header that the other files have.
- Comments are short, in plain English, and say why rather than what. Do not remove
  or shorten existing comments unless they are wrong.

## Building and testing
```sh
./ci.sh                             # build the SDK and all samples
make DESTDIR=/path/to/sdk install   # needs LLVM, see Makefile.inc

export LIBRE_SCE_SDK=/path/to/sdk
make -C samples/libc_test test-ps4 PS4_HOST=<address>
make -C samples/libc_test test-ps5-static PS5_HOST=<address>
```

- `MAKEFLAGS=-j8 ./ci.sh` is a lot faster. Parallel builds must keep working.
- `ci.sh` only builds. It proves nothing about how the code runs on a console.
- Both test suites have the targets `test-ps4`, `test-ps5`, `test-ps4-static` and
  `test-ps5-static`. Run all four when you change libc, libkernel or crt.
- Add a check to a test suite when you fix a bug, and see that it fails without the
  fix.
- Say what was not tested. Payloads and installed apps differ in the memory and the
  permissions they have, so a test in one says little about the other.

### Take care of the consoles
A user program can crash the whole console, the PS5 in particular, and somebody then
has to restart it by hand.
- Only use consoles that the user has given you, and ask before you run something
  that may crash one.
- Test on the PS4 first, then on the PS5, one risky program at a time. Log each step,
  and check that the console is still up before the next one.
- Do not use up all memory of a console.
- Give tests a time limit, and clean up the processes they leave behind.

## Dynamic and static programs
| | Dynamic | Static (`-static`) |
|---|---|---|
| libkernel and threads | Sony's | our `libkernel.a` |
| `syscall` instruction | only the ones in Sony's libkernel | anywhere |
| Sony's libraries | yes | no |

- In a dynamic program, the kernel does not accept system calls from our own code.
  Go through `libc/sce/kernel/syscall.c`, which jumps to one in Sony's libkernel.
- `libkernel.a` can not be used in dynamic programs: Sony's libraries expect the
  thread data of Sony's libkernel.
- Code in `libc/` runs in both kinds of programs, so test both.
- Do not deploy a normal (not `-static`) program that needs no libraries at all. It
  can crash the console.

## Caveats of the consoles
These were found by testing, and may differ between firmwares.

**Memory**
- `mmap()` gives flexible memory, of which apps have little. Most memory is direct
  memory, which must be asked for separately, see `libc/sce/malloc/malloc_pages.c`.
  It is shared with the GPU.
- System processes, which payloads run in, may not have any direct memory.
- `sceKernelVirtualQuery()` does not show mappings near the system libraries. The
  sysctl `KERN_PROC_VMMAP` shows them all.

**`fork()`**, see `libc/sce/runtime/fork.c`
- The PS5 crashes when a child unmaps direct memory of its parent, which it also does
  when it exits. `_Fork()` keeps such memory from the child, and fails with `ENOMEM`
  if `malloc()` uses any. Do not call the system call directly.
- On the PS5, signal handlers crash some children. The kernel does not give the child
  the address of the signal trampoline; only `exec` sets it. libc can not fix that.
- In dynamic programs, Sony's libkernel keeps the thread ID of the parent in the
  child. Do not update it: mutexes locked before `fork()` could then not be unlocked.
  `raise()` works, but `pthread_kill()` of itself does nothing.

**Other**
- Files 0, 1 and 2 are protected by the kernel. `close()` of them fails with `EPERM`
  on the PS4, and kills the process on the PS5. `dup2()` onto them works.
- There is no `/bin/sh`; `system()` and `popen()` use `$SHELL`, if it is set.
- `waitpid()` may not report a crashed child as such, as the crash handler of the
  console steps in first.

## Before you hand over a change
- Do not commit or push unless you are asked to.
- Do not add files from Sony, such as `.sprx` files or SDK headers, or code copied
  from them.
- Keep addresses, names and other private details of the user out of the repository.
- One problem per change. Explain what was wrong, and how you tested the fix.
- Review the result yourself. The SDK already contains AI slop; do not add more.
