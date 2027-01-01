#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

void *one(void *arg)
{
    pthread_mutex_lock(&A);
    puts("one: got A, want B");
    usleep(1000);               /* 放大出事的時間窗 */
    pthread_mutex_lock(&B);
    puts("one: got both");
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    return NULL;
}

void *two(void *arg)
{
    pthread_mutex_lock(&B);     /* 順序和 one 相反 */
    puts("two: got B, want A");
    usleep(1000);
    pthread_mutex_lock(&A);
    puts("two: got both");
    pthread_mutex_unlock(&A);
    pthread_mutex_unlock(&B);
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    setvbuf(stdout, NULL, _IOLBF, 0);
    pthread_create(&t1, NULL, one, NULL);
    pthread_create(&t2, NULL, two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    puts("main: finished");
    return 0;
}
