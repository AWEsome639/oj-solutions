// UOJ #716 【北大集训2021】出题高手
// 部分分版本：n<=2000 走 O(n^2) DP 全询问精确（子任务 1）；
// n>2000 走「区间长度<=300」截断枚举（随机数据的经验长度上界，未证明）
// 只读 stdin，标准输出；不使用线程。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static lll g128(lll a, lll b) { // a>=0,b>0
    while (b) { lll t = a % b; a = b; b = t; }
    return a;
}
struct Frac {
    lll p, q; // p>=0, q>0, gcd=1
    Frac() : p(0), q(1) {}
    Frac(lll a, lll b) : p(a), q(b) {}
};
static void print128(lll x) {
    if (x == 0) { putchar('0'); return; }
    char buf[64]; int t = 0;
    while (x > 0) { buf[t++] = char('0' + (int)(x % 10)); x /= 10; }
    while (t) putchar(buf[--t]);
}
int n, m;
vector<ll> a, pre;

static void readAll() {
    if (scanf("%d", &n) != 1) exit(0);
    a.assign(n + 1, 0);
    pre.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { scanf("%lld", &a[i]); pre[i] = pre[i - 1] + a[i]; }
    if (scanf("%d", &m) != 1) exit(0);
}

// 大 n 路径：按经验长度上界 LENCAP 截断枚举（随机数据下最优区间长度很小；
// 截断是经验规律，未证明 —— 若最优区间更长会 WA）
static const int LENCAP = 300;
static Frac cappedQuery(int ql, int qr) {
    ll bp = 0, bq = 1;                       // 只存最优，扫描中不比 gcd，收尾再约分
    for (int l = ql; l <= qr; l++) {
        int maxL = min(LENCAP, qr - l + 1);
        for (int L = 1; L <= maxL; L++) {
            ll s = pre[l + L - 1] - pre[l - 1];
            ll p = s * s;                     // |s|<=5.005e8 -> p<=2.505e17 安全
            if (p == 0) continue;
            if ((lll)p * bq > (lll)bp * L) { bp = p; bq = L; }
        }
    }
    if (bp == 0) return Frac(0, 1);
    lll g = g128((lll)bp, (lll)bq);
    return Frac((lll)bp / g, (lll)bq / g);
}

// 小 n 精确：枚举所有区间值后做二维 DP 预处理全部询问
// ans[l][r] = max(val[l][r], ans[l+1][r], ans[l][r-1])
struct Frac64 { long long p, q; };
static void solveSmall() {
    // 1-based l,r 都落在 [1,n]，用 (l-1)*n+(r-1)
    vector<Frac64> tab((size_t)n * n);
    for (int l = 1; l <= n; l++) {
        ll s = 0;
        for (int r = l; r <= n; r++) {
            s += a[r];
            long long pp = s * s, LL = r - l + 1, gg = pp ? (long long)g128(pp, LL) : 1;
            tab[(size_t)(l - 1) * n + (r - 1)] = Frac64{pp ? pp / gg : 0, pp ? LL / gg : 1};
        }
    }
    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            size_t id = (size_t)(l - 1) * n + (r - 1);
            Frac64 v = tab[id];
            if (l + 1 <= r) { Frac64 w = tab[(size_t)l * n + (r - 1)];
                if ((lll)v.p * w.q < (lll)w.p * v.q) v = w; }
            if (l <= r - 1) { Frac64 w = tab[(size_t)(l - 1) * n + (r - 2)];
                if ((lll)v.p * w.q < (lll)w.p * v.q) v = w; }
            tab[id] = v;
        }
    }
    for (int i = 0; i < m; i++) {
        int ql, qr; scanf("%d %d", &ql, &qr);
        Frac64 v = tab[(size_t)(ql - 1) * n + (qr - 1)];
        print128((lll)v.p); putchar(' '); print128((lll)v.q); putchar('\n');
    }
}

int main() {
    readAll();
    if (n <= 2000) { solveSmall(); return 0; }
    for (int i = 0; i < m; i++) {
        int ql, qr; scanf("%d %d", &ql, &qr);
        Frac v = cappedQuery(ql, qr);
        print128(v.p); putchar(' '); print128(v.q); putchar('\n');
    }
    return 0;
}
