// 【清华集训2017】生成树计数   (UOJ #335)
// 标准 IO + main。
//
// Prüfer：度序列 d（d_i>=1, sum d_i=2n-2）的树有 (n-2)!/prod(d_i-1)! 棵，
// 第 (i,j) 条树边有 a_i*a_j 种接法 => 树权 prod a_i^{d_i}。令 e_i=d_i-1，e 求和 n-2：
//   Ans/(n-2)! = [x^{n-2}] e^{Sx} * A(x),
//   A(x) = sum_j K_j(x) prod_{i!=j} H_i(x),
//   H_i(x)=a_i R_m(a_i x)（deg m），K_i(x)=a_i R_{2m}(a_i x)（deg 2m），
//   R_0=1, R_k=(1+y)R_{k-1}+y R'_{k-1}  <=>  r_t^{(k)}=(t+1)r_t^{(k-1)}+r_{t-1}^{(k-1)}。
//
// 不逐棵乘：R_m(0)=1，令 L(y)=log R_m(y)=sum c_k y^k，T(y)=R_{2m}(y)/R_m(y)=sum t_k y^k，
// p_k=sum_i a_i^k（p_0=n），则
//   prod_i H_i = (prod a_i)*exp(sum_k c_k p_k x^k),
//   A(x)       = prod_i H_i(x) * sum_k t_k p_k x^k,
// 全部化为定长幂级数 exp/log/inv + 一次线性因子乘积树，O(n log^2 n)。
#include <cstdio>
#include <cstring>
#include <cassert>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int ROOT = 3;

static int pw(int a, ll b) {
    ll r = 1, x = a;
    while (b) { if (b & 1) r = r * x % MOD; x = x * x % MOD; b >>= 1; }
    return (int)r;
}

// ---------- NTT ----------
static vector<int> rt = {0, 1};
static void ensure_roots(int n) {
    if ((int)rt.size() >= n) return;
    int k = __builtin_ctz((unsigned)rt.size());
    rt.resize(n);
    while ((1 << k) < n) {
        int e = pw(ROOT, (MOD - 1) >> (k + 1));
        for (int i = 1 << (k - 1); i < (1 << k); i++) {
            rt[2 * i] = rt[i];
            rt[2 * i + 1] = (ll)rt[i] * e % MOD;
        }
        k++;
    }
}
static void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    ensure_roots(n);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = (ll)a[i + j + len] * rt[len + j] % MOD;
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + len] = y;
            }
        }
    }
    if (inv) {
        reverse(a.begin() + 1, a.end());
        int ninv = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (ll)a[i] * ninv % MOD;
    }
}

static vector<int> mulPoly(const vector<int>& A, const vector<int>& B, int need) {
    if (A.empty() || B.empty() || need <= 0) return vector<int>();
    int na = (int)min((size_t)need, A.size());
    int nb = (int)min((size_t)need, B.size());
    int outn = (int)min((ll)na + nb - 1, (ll)need);
    if (outn <= 0) return vector<int>();
    if ((ll)na * nb <= 1024) {
        vector<int> c(outn, 0);
        for (int i = 0; i < na; i++) {
            if (!A[i]) continue;
            int lim = min(nb, outn - i);
            for (int j = 0; j < lim; j++) c[i + j] = (c[i + j] + (ll)A[i] * B[j]) % MOD;
        }
        return c;
    }
    int sz = 1; while (sz < na + nb - 1) sz <<= 1;
    vector<int> a(A.begin(), A.begin() + na), b(B.begin(), B.begin() + nb);
    a.resize(sz); b.resize(sz);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < sz; i++) a[i] = (ll)a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(outn);
    return a;
}

static vector<int> polyInv(const vector<int>& A, int m) {  // A[0] != 0
    vector<int> g(1, pw(A[0], MOD - 2));
    int cur = 1;
    while (cur < m) {
        int nxt = min(cur * 2, m);
        vector<int> Ag = mulPoly(A, g, nxt);
        Ag.resize(nxt, 0);
        for (int i = 0; i < nxt; i++) if (Ag[i]) Ag[i] = MOD - Ag[i];
        Ag[0] += 2; if (Ag[0] >= MOD) Ag[0] -= MOD;
        g = mulPoly(g, Ag, nxt);
        g.resize(nxt, 0);
        cur = nxt;
    }
    return g;
}

vector<int> gInv;  // 1..k 的逆元

static vector<int> polyLog(const vector<int>& A, int m) {  // A[0]==1
    if (m <= 1) return vector<int>(1, 0);
    vector<int> d(m - 1);
    for (int i = 1; i < m && i < (int)A.size(); i++) d[i - 1] = (ll)A[i] * i % MOD;
    vector<int> iv = polyInv(A, m);
    vector<int> q = mulPoly(d, iv, m - 1);
    vector<int> res(m, 0);
    for (int i = 0; i < (int)q.size() && i + 1 < m; i++) res[i + 1] = (ll)q[i] * gInv[i + 1] % MOD;
    return res;
}

static vector<int> polyExp(const vector<int>& G, int m) {  // G[0]==0
    vector<int> e(1, 1);
    int cur = 1;
    while (cur < m) {
        int nxt = min(cur * 2, m);
        vector<int> lg = polyLog(e, nxt);
        vector<int> h(nxt, 0);
        for (int i = 0; i < nxt; i++) {
            int gi = (i < (int)G.size()) ? G[i] : 0;
            h[i] = gi - lg[i]; if (h[i] < 0) h[i] += MOD;
        }
        h[0] += 1; if (h[0] >= MOD) h[0] -= MOD;
        e = mulPoly(e, h, nxt);
        e.resize(nxt, 0);
        cur = nxt;
    }
    return e;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    assert(n >= 1 && n <= 30000);
    assert(m >= 0 && m <= 30);
    vector<int> a(n);
    ll S = 0;
    for (int i = 0; i < n; i++) {
        assert(scanf("%d", &a[i]) == 1);
        assert(a[i] >= 1 && a[i] < MOD);
        S += a[i]; if (S >= MOD) S -= MOD;
    }
    if (n == 1) { printf(m == 0 ? "1\n" : "0\n"); return 0; }

    int L = n - 1;              // 需要 x^0..x^{n-2}
    gInv.assign(L + 2, 1);
    for (int i = 2; i <= L + 1; i++) gInv[i] = (ll)(MOD - MOD / i) * gInv[MOD % i] % MOD;

    // R_0..R_{2m}
    vector<vector<int> > R(2 * m + 1);
    R[0].assign(1, 1);
    for (int k = 1; k <= 2 * m; k++) {
        const vector<int>& pr = R[k - 1];
        vector<int> cur(pr.size() + 1, 0);
        for (size_t t = 0; t < pr.size(); t++) {
            cur[t] = (cur[t] + (ll)(t + 1) * pr[t]) % MOD;
            cur[t + 1] = (cur[t + 1] + pr[t]) % MOD;
        }
        R[k].swap(cur);
    }
    const vector<int>& rM = R[m];
    const vector<int>& r2M = R[2 * m];

    int M = n - 2;  // 需要的 p 指数上界之外的个数：p 指标 0..L-1

    // c_k = [y^k] log R_m(y)（k=1..L-1）：w=R_m'/R_m
    // u_k = [y^k] 1/R_m(y)，t_k = [y^k] R_{2m}(y)/R_m(y)
    int degM = (int)rM.size() - 1, deg2 = (int)r2M.size() - 1;
    vector<int> c(L, 0), t(L, 0);
    {
        vector<int> w(L - 1, 0), u(L, 1);
        // 除法递推（除数常数项 1）：w_k = R'_k - sum_{s=1..degM} r_s w_{k-s}
        for (int k = 0; k < L - 1; k++) {
            ll v = (k + 1 <= degM) ? rM[k + 1] * (ll)(k + 1) % MOD : 0;
            int lim = min(k, degM);
            for (int s = 1; s <= lim; s++) v -= (ll)rM[s] * w[k - s] % MOD;
            w[k] = (int)((v % MOD + MOD) % MOD);
        }
        for (int k = 1; k < L; k++) {
            ll v = 0;
            int lim = min(k, degM);
            for (int s = 1; s <= lim; s++) v += (ll)rM[s] * u[k - s] % MOD;
            u[k] = (int)((MOD - v % MOD) % MOD);
        }
        for (int k = 0; k < L; k++) {
            ll v = 0;
            int lim = min(k, deg2);
            for (int s = 0; s <= lim; s++) v += (ll)r2M[s] * u[k - s] % MOD;
            t[k] = (int)(v % MOD);
        }
        for (int k = 0; k < L - 1; k++) c[k + 1] = (ll)w[k] * gInv[k + 1] % MOD;
    }

    // p_k = sum a_i^k：Q(x)=prod(1-a_i x)，p_{k}=-[x^{k-1}](Q'/Q)
    vector<int> p(L, 0);
    p[0] = n % MOD;
    {
        vector<vector<int> > cur(n);
        for (int i = 0; i < n; i++) { cur[i].resize(2); cur[i][0] = 1; cur[i][1] = (a[i] == 0 ? 0 : MOD - a[i]); }
        int sz = n;
        while (sz > 1) {
            vector<vector<int> > nxt;
            nxt.reserve((sz + 1) / 2);
            for (int i = 0; i + 1 < sz; i += 2) nxt.push_back(mulPoly(cur[i], cur[i + 1], L));
            if (sz & 1) nxt.push_back(cur[sz - 1]);
            cur.swap(nxt);
            sz = (int)cur.size();
        }
        const vector<int>& Q = cur[0];
        int need = L - 1;  // 0..n-3
        if (need >= 1) {
            vector<int> d(min(need, (int)Q.size() - 1));
            for (int i = 1; i < (int)Q.size() && i - 1 < (int)d.size(); i++) d[i - 1] = (ll)Q[i] * i % MOD;
            vector<int> iv = polyInv(Q, need);
            vector<int> q = mulPoly(d, iv, need);
            for (int k = 1; k < L; k++) {
                int idx = k - 1;
                if (idx < (int)q.size()) p[k] = q[idx] ? MOD - q[idx] : 0;
            }
        }
    }

    // G_k = c_k p_k, B_k = t_k p_k
    vector<int> G(L, 0), B(L, 0);
    for (int k = 1; k < L; k++) G[k] = (ll)c[k] * p[k] % MOD;
    for (int k = 0; k < L; k++) B[k] = (ll)t[k] * p[k] % MOD;

    vector<int> E = polyExp(G, L);
    vector<int> A = mulPoly(E, B, L);
    // 乘 prod a_i
    ll pa = 1;
    for (int i = 0; i < n; i++) pa = pa * a[i] % MOD;
    for (int i = 0; i < (int)A.size(); i++) A[i] = (ll)A[i] * pa % MOD;

    // 收尾：ans = (n-2)! * sum_t A_t S^{n-2-t}/(n-2-t)!
    int N = n - 2;
    vector<int> fact(N + 1), spow(N + 1, 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = (ll)fact[i - 1] * i % MOD;
    for (int i = 1; i <= N; i++) spow[i] = (ll)spow[i - 1] * (ll)(S % MOD) % MOD;
    vector<int> invfact(N + 1);
    invfact[N] = pw(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invfact[i - 1] = (ll)invfact[i] * i % MOD;
    ll acc = 0;
    for (int k = 0; k <= N && k < (int)A.size(); k++) {
        acc += (ll)A[k] * spow[N - k] % MOD * invfact[N - k] % MOD;
        if (acc >= MOD) acc -= MOD;
    }
    printf("%d\n", (int)(acc * fact[N] % MOD));
    return 0;
}
