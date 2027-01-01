#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define N 5     /* 執行緒數 */
#define M 3     /* 資源種類數 */

int available[M]     = { 3, 3, 2 };
int maximum[N][M]    = { {7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3} };
int allocation[N][M] = { {0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2} };
int need[N][M];

static bool leq(const int *x, const int *y)     /* x <= y ? */
{
    for (int j = 0; j < M; j++)
        if (x[j] > y[j])
            return false;
    return true;
}

static bool is_safe(void)
{
    int  work[M];
    bool finish[N] = { false };
    int  done = 0;

    memcpy(work, available, sizeof(work));
    for (bool found = true; found; ) {
        found = false;
        for (int i = 0; i < N; i++) {
            if (finish[i] || !leq(need[i], work))
                continue;
            for (int j = 0; j < M; j++)
                work[j] += allocation[i][j];
            finish[i] = found = true;
            done++;
        }
    }
    return done == N;
}

int request_resources(int i, const int req[])
{
    if (!leq(req, need[i]))   return -1;    /* 超過宣告的最大值 */
    if (!leq(req, available)) return -1;    /* 現在不夠，要等 */

    for (int j = 0; j < M; j++) {           /* 先假裝給 */
        available[j]     -= req[j];
        allocation[i][j] += req[j];
        need[i][j]       -= req[j];
    }
    if (is_safe())
        return 0;

    for (int j = 0; j < M; j++) {           /* 不安全，還原 */
        available[j]     += req[j];
        allocation[i][j] -= req[j];
        need[i][j]       += req[j];
    }
    return -1;
}

int main(void)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];

    printf("initial safe? %d\n", is_safe());
    printf("T1 (1,0,2) -> %d\n", request_resources(1, (int[]){1,0,2}));
    printf("T4 (3,3,0) -> %d\n", request_resources(4, (int[]){3,3,0}));
    printf("T0 (0,2,0) -> %d\n", request_resources(0, (int[]){0,2,0}));
    return 0;
}
