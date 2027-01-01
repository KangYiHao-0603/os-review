#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static long n = 1000000;
static int count = 5;              /* 兩條執行緒共用 */

static void *producer(void *arg)
{
    for (long i = 0; i < n; i++)
        count++;                   /* 讀、加一、寫回：三個動作 */
    return NULL;
}

static void *consumer(void *arg)
{
    for (long i = 0; i < n; i++)
        count--;
    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t p, c;

    if (argc > 1)
        n = atol(argv[1]);
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    printf("n=%ld count=%d (should be 5)\n", n, count);
    return 0;
}
