// LOJ 10008 「一本通 1.1 练习 4」家庭作业
// 贪心：按学分降序，每个作业安排在 <= 截止日期的最晚空闲天；并查集维护"最晚空闲天"。
#include <cstdio>
#include <algorithm>
using namespace std;

struct Job { int d, c; };
static bool cmp(const Job &a, const Job &b) { return a.c > b.c; }
static Job jb[1000005];
static int par[700005];

static int find(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) { int nx = par[x]; par[x] = r; x = nx; }
    return r;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    int maxd = 0;
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &jb[i].d, &jb[i].c);
        if (jb[i].d > maxd) maxd = jb[i].d;
    }
    sort(jb, jb + N, cmp);
    for (int i = 0; i <= maxd; i++) par[i] = i;
    long long ans = 0;
    for (int i = 0; i < N; i++) {
        int d = jb[i].d;
        if (d > maxd) d = maxd;
        int p = find(d);
        if (p > 0) { ans += jb[i].c; par[p] = find(p - 1); }
    }
    printf("%lld\n", ans);
    return 0;
}
