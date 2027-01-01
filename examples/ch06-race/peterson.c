#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

#define N 5000000

static atomic_int flag[2];
static atomic_int turn;
static atomic_int inside;          /* 現在有幾條在臨界區 */
static int count;                  /* 由臨界區保護 */
static int broken[2];              /* 各自發現幾次「不只我一個」 */

static void enter(int i)
{
    int j = 1 - i;

    atomic_store_explicit(&flag[i], 1, memory_order_relaxed);
    atomic_store_explicit(&turn, j, memory_order_relaxed);
#ifdef FENCE
    atomic_thread_fence(memory_order_seq_cst);
#endif
    while (atomic_load_explicit(&flag[j], memory_order_acquire) &&
           atomic_load_explicit(&turn, memory_order_acquire) == j)
        ;                          /* 空轉 */
}

static void leave(int i)
{
    atomic_store_explicit(&flag[i], 0, memory_order_release);
}

static void *work(void *arg)
{
    int i = *(int *)arg;

    for (int k = 0; k < N; k++) {
        enter(i);
        if (atomic_fetch_add_explicit(&inside, 1, memory_order_relaxed) != 0)
            broken[i]++;
        count++;
        atomic_fetch_sub_explicit(&inside, 1, memory_order_relaxed);
        leave(i);
    }
    return NULL;
}

int main(void)
{
    pthread_t t[2];
    int id[2] = { 0, 1 };

    for (int i = 0; i < 2; i++)
        pthread_create(&t[i], NULL, work, &id[i]);
    for (int i = 0; i < 2; i++)
        pthread_join(t[i], NULL);
    printf("count=%d (should be %d), both inside: %d times\n",
           count, 2 * N, broken[0] + broken[1]);
    return 0;
}
