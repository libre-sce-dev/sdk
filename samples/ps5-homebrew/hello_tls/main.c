#include <stdio.h>
#include <threads.h>

_Thread_local int tls_value = 0;

int worker(void *arg)
{
    (void)arg;

    tls_value = 42;

    printf("worker: tls_value = %d, address = %p\n",
           tls_value, (void *)&tls_value);

    return 0;
}

int main(void)
{
    thrd_t thread;

    tls_value = 7;

    printf("main:   tls_value = %d, address = %p\n",
           tls_value, (void *)&tls_value);

    if (thrd_create(&thread, worker, NULL) != thrd_success) {
        fprintf(stderr, "thrd_create failed\n");
        return 1;
    }

    thrd_join(thread, NULL);

    printf("main:   tls_value = %d, address = %p\n",
           tls_value, (void *)&tls_value);

    return 0;
}
