// UOJ #585 【ZJOI2020】传统艺能
// 每个节点独立：状态 f=tag[o]=1, g=tag[o]=0 且(某祖先 tag=1), h=tag[o]=0 且祖先全 0
// 一次操作按查询区间与 o / parent(o) 的关系分 5 类，得到 3x3 计数矩阵；
// 由于 h=1-f-g，可压成 (f,g) 的 2x2 仿射转移，逐节点做 k 次幂。
#include <cstdio>
#include <vector>

typedef long long ll;
static const int MOD = 998244353;

// 2x2 仿射矩阵 [[a,b,c],[d,e,f],[0,0,1]]，元素存成 6 元组
struct Aff {
    ll a, b, c, d, e, f;
};

static inline Aff mul(const Aff &x, const Aff &y) {
    Aff r;
    r.a = (x.a * y.a + x.b * y.d) % MOD;
    r.b = (x.a * y.b + x.b * y.e) % MOD;
    r.c = (x.a * y.c + x.b * y.f + x.c) % MOD;
    r.d = (x.d * y.a + x.e * y.d) % MOD;
    r.e = (x.d * y.b + x.e * y.e) % MOD;
    r.f = (x.d * y.c + x.e * y.f + x.f) % MOD;
    return r;
}

static ll modpow(ll a, ll b) {
    ll r = 1 % MOD;
    a %= MOD;
    if (a < 0) a += MOD;
    while (b > 0) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    int n;
    ll k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;

    int m = 2 * n - 1;
    std::vector<int> L(m), R(m), par(m, -1), lc(m, -1), rc(m, -1), stk;
    std::vector<int> a;
    a.reserve(n > 1 ? n - 1 : 1);
    for (int i = 0; i < n - 1; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        a.push_back(x);
    }

    // 按先序建树（迭代，避免深递归爆栈）
    int cnt = 0;
    L[0] = 1; R[0] = n; ++cnt;
    stk.push_back(0);
    int ptr = 0;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        if (L[u] == R[u]) continue;
        int mid = a[ptr++];
        int l = cnt++;
        int r = cnt++;
        L[l] = L[u]; R[l] = mid;
        L[r] = mid + 1; R[r] = R[u];
        par[l] = u; par[r] = u;
        lc[u] = l; rc[u] = r;
        stk.push_back(r);
        stk.push_back(l);
    }

    ll T = (ll)n * (n + 1) / 2 % MOD;
    ll invT = modpow(T, MOD - 2);
    ll ans = 0;

    // 根特判：tag[root]=1 当且仅当查询恰为 [1,n]，概率 1/T（k>=1）
    if (n >= 1) ans = invT;

    for (int u = 1; u < cnt; ++u) {
        int p = par[u];
        if (p < 0) continue;
        ll Lo = L[u], Ro = R[u], Lp = L[p], Rp = R[p];
        ll Co = Lo % MOD * ((n - Ro + 1) % MOD) % MOD;              // 包含 o 的区间数
        ll No = ((Lo % MOD) * ((Lo - 1) % MOD) % MOD * ((MOD + 1) / 2) % MOD
                 + ((n - Ro) % MOD) * ((n - Ro + 1) % MOD) % MOD * ((MOD + 1) / 2)) % MOD;
        ll Cp = Lp % MOD * ((n - Rp + 1) % MOD) % MOD;              // 包含 parent 的区间数
        ll Np = ((Lp % MOD) * ((Lp - 1) % MOD) % MOD * ((MOD + 1) / 2) % MOD
                 + ((n - Rp) % MOD) * ((n - Rp + 1) % MOD) % MOD * ((MOD + 1) / 2)) % MOD;

        ll e = (T - No - Co) % MOD;                  // 与 o 相交但不包含 o
        ll A = (Co - Cp) % MOD;                      // o 被包含、parent 不被包含（canonical）
        ll dp = (T - Np - Cp) % MOD;                 // parent 被访问但未被包含
        ll B = (dp - A - e) % MOD;                   // parent 下推但 o 与查询不交

        e = (e % MOD + MOD) % MOD;
        A = (A % MOD + MOD) % MOD;
        B = (B % MOD + MOD) % MOD;

        Aff base;
        base.a = (1 - (e + A) % MOD * invT) % MOD;    // f' = (1-e-A) f + B g + A
        base.b = B * invT % MOD;
        base.c = A * invT % MOD;
        base.d = (MOD - Cp) * invT % MOD;            // g' = -Cp f + Np g + Cp
        base.e = Np * invT % MOD;
        base.f = Cp * invT % MOD;
        base.a = (base.a % MOD + MOD) % MOD;

        ll vf = 0, vg = 0;
        ll kk = k;
        Aff cur = base;
        while (kk > 0) {
            if (kk & 1) {
                ll nf = (cur.a * vf + cur.b * vg + cur.c) % MOD;
                ll ng = (cur.d * vf + cur.e * vg + cur.f) % MOD;
                vf = nf; vg = ng;
            }
            kk >>= 1;
            if (kk > 0) cur = mul(cur, cur);
        }
        ans = (ans + vf) % MOD;
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
