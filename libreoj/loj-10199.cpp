// LOJ 10199 「一本通 6.2 练习 2」轻拍牛头
// cnt[v] = v 出现的次数; f[v] = sum_{d | v} cnt[d] (含自身)
// 对每个 d 做倍数筛累加 cnt[d] 到 f[d], f[2d], ...
// 答案 = f[a_i] - 1 (去掉自己)
#include <cstdio>

static const int MAXV = 1000000;
static int cnt[MAXV + 1];
static int f[MAXV + 1];

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    static int a[100005];
    int mx = 0;
    for (int i = 0; i < N; ++i) {
        scanf("%d", &a[i]);
        ++cnt[a[i]];
        if (a[i] > mx) mx = a[i];
    }
    for (int d = 1; d <= mx; ++d) {
        int c = cnt[d];
        if (!c) continue;
        for (int v = d; v <= mx; v += d) f[v] += c;
    }
    for (int i = 0; i < N; ++i) printf("%d\n", f[a[i]] - 1);
    return 0;
}
