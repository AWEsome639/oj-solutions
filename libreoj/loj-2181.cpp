#include <cstdio>
#include <algorithm>
using namespace std;

static int a[4100];
static int n, M;
static long long fac[13], ans;

static void swapBlocks(int p, int q, int len) {
    for (int i = 0; i < len; ++i) swap(a[p + i], a[q + i]);
}

static bool blockOk(int p, int len) {
    return a[p + len - 1] + 1 == a[p + len];
}

static void dfs(int x, int used) {
    if (x == n) {
        for (int i = 1; i <= M; ++i)
            if (a[i] != i) return;
        ans += fac[used];
        return;
    }
    int wz = 1 << x;
    int bad[2], cnt = 0;
    for (int i = 1; i <= M; i += wz * 2) {
        if (a[i + wz - 1] + 1 != a[i + wz]) {
            if (cnt == 2) return;
            bad[cnt++] = i;
        }
    }
    if (cnt == 0) {
        dfs(x + 1, used);
    } else if (cnt == 1) {
        int p = bad[0];
        swapBlocks(p, p + wz, wz);
        if (blockOk(p, wz)) dfs(x + 1, used + 1);
        swapBlocks(p, p + wz, wz);
    } else {
        int p = bad[0], q = bad[1];
        for (int u = 0; u < 2; ++u) {
            for (int v = 0; v < 2; ++v) {
                int s1 = p + u * wz;
                int s2 = q + v * wz;
                swapBlocks(s1, s2, wz);
                if (blockOk(p, wz) && blockOk(q, wz)) dfs(x + 1, used + 1);
                swapBlocks(s1, s2, wz);
            }
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    M = 1 << n;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i;
    for (int i = 1; i <= M; ++i) scanf("%d", &a[i]);
    ans = 0;
    dfs(0, 0);
    printf("%lld\n", ans);
    return 0;
}
