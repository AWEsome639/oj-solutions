// LibreOJ #6283 数列分块入门 7
// 区间加、区间乘、单点询问（mod 10007）。
// 每块维护 (mul, add)：真实值 = a[i]*mul + add （均在 mod 10007 下）
//   区间乘 c：mul*=c, add*=c    区间加 c：add+=c
//   边界块先 pushdown 把 a[i] 还原成真实值再局部修改。
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 10007;
static const int MAXN = 100005;
static const int MAXB = 340;
static int n, B, nb;
static ll a[MAXN], mul_[MAXB], add_[MAXB];
static inline ll norm(ll x) { x %= MOD; if (x < 0) x += MOD; return x; }
static void pushdown(int b) {
    int l = b * B, r = min(n, (b + 1) * B);
    for (int i = l; i < r; ++i) a[i] = norm(a[i] * mul_[b] + add_[b]);
    mul_[b] = 1; add_[b] = 0;
}
static void applyFull(int b, int op, ll c) {
    if (op == 0) add_[b] = norm(add_[b] + c);
    else { mul_[b] = norm(mul_[b] * c); add_[b] = norm(add_[b] * c); }
}
static void rangeOp(int l, int r, int op, ll c) {
    int bl = l / B, br = r / B;
    if (bl == br) {
        pushdown(bl);
        for (int i = l; i <= r; ++i) a[i] = (op == 0) ? norm(a[i] + c) : norm(a[i] * c);
        return;
    }
    pushdown(bl);
    for (int i = l; i < (bl + 1) * B; ++i) a[i] = (op == 0) ? norm(a[i] + c) : norm(a[i] * c);
    for (int b = bl + 1; b < br; ++b) applyFull(b, op, c);
    pushdown(br);
    for (int i = br * B; i <= r; ++i) a[i] = (op == 0) ? norm(a[i] + c) : norm(a[i] * c);
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    B = 1; while ((ll)B * B < n) ++B;
    nb = (n + B - 1) / B;
    for (int i = 0; i < n; ++i) { ll x; scanf("%lld", &x); a[i] = norm(x); }
    for (int b = 0; b < nb; ++b) { mul_[b] = 1; add_[b] = 0; }
    for (int q = 0; q < n; ++q) {
        int opt, l, r; ll c;
        if (scanf("%d %d %d %lld", &opt, &l, &r, &c) != 4) break;
        if (opt == 2) {
            int idx = r - 1;
            if (idx < 0) idx = 0; if (idx >= n) idx = n - 1;
            int b = idx / B;
            printf("%lld\n", norm(a[idx] * mul_[b] + add_[b]));
            continue;
        }
        --l; --r;
        if (l > r) { int t = l; l = r; r = t; }
        rangeOp(l, r, opt, norm(c));
    }
    return 0;
}
