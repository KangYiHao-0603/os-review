#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

struct account {
    pthread_mutex_t lock;
    long balance;
};

/* 兩把鎖永遠先鎖位址小的那把 */
static void lock_two(struct account *x, struct account *y)
{
    if ((uintptr_t)x > (uintptr_t)y) {
        struct account *tmp = x;
        x = y;
        y = tmp;
    }
    pthread_mutex_lock(&x->lock);
    if (x != y)
        pthread_mutex_lock(&y->lock);
}

static void unlock_two(struct account *x, struct account *y)
{
    pthread_mutex_unlock(&x->lock);
    if (x != y)
        pthread_mutex_unlock(&y->lock);
}

static void transfer(struct account *from, struct account *to, long n)
{
    lock_two(from, to);
    from->balance -= n;
    to->balance   += n;
    unlock_two(from, to);
}

static struct account checking = { PTHREAD_MUTEX_INITIALIZER, 2000000 };
static struct account savings  = { PTHREAD_MUTEX_INITIALIZER, 2000000 };

static void *c2s(void *arg)
{
    for (int i = 0; i < 1000000; i++)
        transfer(&checking, &savings, 1);
    return NULL;
}

static void *s2c(void *arg)
{
    for (int i = 0; i < 1000000; i++)
        transfer(&savings, &checking, 2);
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, c2s, NULL);
    pthread_create(&t2, NULL, s2c, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("checking=%ld savings=%ld total=%ld\n",
           checking.balance, savings.balance,
           checking.balance + savings.balance);
    return 0;
}
