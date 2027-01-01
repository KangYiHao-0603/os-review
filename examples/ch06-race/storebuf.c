#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

#define ROUNDS 1000000

static _Alignas(64) atomic_int x;  /* 各占一條快取線 */
static _Alignas(64) atomic_int y;
static _Alignas(64) atomic_int arrived;
static int r0, r1;

static void meet(int target)       /* 等兩條都到齊再走 */
{
    atomic_fetch_add(&arrived, 1);
    while (atomic_load(&arrived) < target)
        ;
}

static int store_then_load(atomic_int *mine, atomic_int *other)
{
    atomic_store_explicit(mine, 1, memory_order_relaxed);
#ifdef FENCE
    atomic_thread_fence(memory_order_seq_cst);
#endif
    return atomic_load_explicit(other, memory_order_relaxed);
}

static void *second(void *arg)
{
    for (int i = 0; i < ROUNDS; i++) {
        meet(4 * i + 2);
        r1 = store_then_load(&y, &x);
        meet(4 * i + 4);
    }
    return NULL;
}

int main(void)
{
    pthread_t t;
    int both_zero = 0;

    pthread_create(&t, NULL, second, NULL);
    for (int i = 0; i < ROUNDS; i++) {
        atomic_store(&x, 0);
        atomic_store(&y, 0);
        meet(4 * i + 2);
        r0 = store_then_load(&x, &y);
        meet(4 * i + 4);
        if (r0 == 0 && r1 == 0)
            both_zero++;
    }
    pthread_join(t, NULL);
    printf("r0=0 and r1=0: %d / %d\n", both_zero, ROUNDS);
    return 0;
}
