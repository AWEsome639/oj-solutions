// P1881 绳子对折
// 折点 p：较短一边长度 d=min(p, L-p)，把 [p-d, p+d] 这段按 p 镜像，
// 要求「每个位置是结 ⇔ 它关于 p 的镜像位置也是结」⇒ 结的分布关于 p 对称。
#include <cstdio>
#include <cstring>
static bool knot[10005];
int main() {
    int n, L;
    if (scanf("%d %d", &n, &L) != 2) return 0;
    memset(knot, 0, sizeof(knot));
    for (int i = 0; i < n; ++i) { int x; scanf("%d", &x); if (x >= 0 && x <= L) knot[x] = true; }
    int ans = 0;
    for (int p = 1; p < L; ++p) {
        int d = p < L - p ? p : L - p;
        bool ok = true;
        for (int x = p - d; x <= p + d; ++x) {
            int m = 2 * p - x;
            if (m < 0 || m > L) { ok = false; break; }
            if (knot[x] != knot[m]) { ok = false; break; }
        }
        if (ok) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
