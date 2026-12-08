// [NOIP 2010 提高组] 机器翻译：FIFO 缓存模拟
#include <cstdio>
static int q[1005];
static char inmem[1005];
int main() {
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    int head = 0, tail = 0, cnt = 0, ans = 0;
    for (int i = 0; i < N; ++i) {
        int w;
        scanf("%d", &w);
        if (inmem[w]) continue;
        ++ans;
        if (cnt == M) { inmem[q[head]] = 0; head = (head + 1) % (M + 1); --cnt; }
        q[tail] = w; tail = (tail + 1) % (M + 1);
        inmem[w] = 1; ++cnt;
    }
    printf("%d\n", ans);
    return 0;
}
