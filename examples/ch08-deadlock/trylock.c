#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

struct job {
    const char *name;
    pthread_mutex_t *first, *second;
    unsigned seed;
};

void *work(void *arg)
{
    struct job *j = arg;
    int retry = 0;

    for (;;) {
        pthread_mutex_lock(j->first);
        usleep(1000);
        if (pthread_mutex_trylock(j->second) == 0)  /* 0 才是成功 */
            break;
        pthread_mutex_unlock(j->first);             /* 拿不到就全放 */
        retry++;
        usleep(rand_r(&j->seed) % 3000);            /* 隨機退避 */
    }
    printf("%s: got both after %d retries\n", j->name, retry);
    pthread_mutex_unlock(j->second);
    pthread_mutex_unlock(j->first);
    return NULL;
}

int main(void)
{
    struct job one = { "one", &A, &B, 1 };
    struct job two = { "two", &B, &A, 2 };
    pthread_t t1, t2;

    pthread_create(&t1, NULL, work, &one);
    pthread_create(&t2, NULL, work, &two);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    puts("main: finished");
    return 0;
}
