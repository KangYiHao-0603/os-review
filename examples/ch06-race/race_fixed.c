#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

#define N 1000000

static int count = 5;              /* 還是普通的 int */
static atomic_int flag[2];
static atomic_int turn;

static void enter(int i)
{
    int j = 1 - i;

    atomic_store(&flag[i], 1);     /* 沒有 _explicit：預設 seq_cst */
    atomic_store(&turn, j);
    while (atomic_load(&flag[j]) && atomic_load(&turn) == j)
        ;
}

static void leave(int i)
{
    atomic_store(&flag[i], 0);
}

static void *producer(void *arg)
{
    for (long i = 0; i < N; i++) {
        enter(0);
        count++;
        leave(0);
    }
    return NULL;
}

static void *consumer(void *arg)
{
    for (long i = 0; i < N; i++) {
        enter(1);
        count--;
        leave(1);
    }
    return NULL;
}

int main(void)
{
    pthread_t p, c;

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    printf("count=%d (should be 5)\n", count);
    return 0;
}
