#include <bits/stdc++.h>
using namespace std;

static const int MOD = 167772161;
static const int G = 3;

int mod_pow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

vector<int> roots{0, 1};
int base = 1;
vector<int> rev;
int rev_base = -1;

void ensure_base(int nbase) {
    if (nbase <= base) return;
    roots.resize(1 << nbase);
    while (base < nbase) {
        int z = mod_pow(G, (MOD - 1) >> (base + 1));
        for (int i = 1 << (base - 1); i < (1 << base); ++i) {
            roots[2 * i] = roots[i];
            roots[2 * i + 1] = (long long)roots[i] * z % MOD;
        }
        ++base;
    }
}

void ntt(vector<int>& a) {
    int n = (int)a.size();
    if (n == 1) return;
    int nbase = 0;
    while ((1 << nbase) < n) ++nbase;
    ensure_base(nbase);
    if (rev_base != nbase) {
        rev.resize(1 << nbase);
        if (nbase == 0) {
            rev[0] = 0;
        } else {
            for (int i = 0; i < (1 << nbase); ++i)
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (nbase - 1));
        }
        rev_base = nbase;
    }
    for (int i = 0; i < n; ++i)
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k <<= 1) {
        for (int i = 0; i < n; i += (k << 1)) {
            for (int j = 0; j < k; ++j) {
                int z = (long long)roots[k + j] * a[i + j + k] % MOD;
                int x = a[i + j];
                int u = x + z;
                if (u >= MOD) u -= MOD;
                int v = x - z;
                if (v < 0) v += MOD;
                a[i + j] = u;
                a[i + j + k] = v;
            }
        }
    }
}

void intt(vector<int>& a) {
    reverse(a.begin() + 1, a.end());
    ntt(a);
    int invn = mod_pow((int)a.size(), MOD - 2);
    for (int &x : a) x = (long long)x * invn % MOD;
}

vector<int> multiply(const vector<int>& a, const vector<int>& b, int need = -1) {
    if (a.empty() || b.empty()) return vector<int>();
    int full = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < full) n <<= 1;
    vector<int> fa(n, 0), fb(n, 0);
    for (int i = 0; i < (int)a.size(); ++i) fa[i] = a[i];
    for (int i = 0; i < (int)b.size(); ++i) fb[i] = b[i];
    ntt(fa);
    ntt(fb);
    for (int i = 0; i < n; ++i) fa[i] = (long long)fa[i] * fb[i] % MOD;
    intt(fa);
    if (need >= 0 && (int)fa.size() > need) fa.resize(need);
    else if (need < 0 && (int)fa.size() > full) fa.resize(full);
    return fa;
}

vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int len = m << 1;
        vector<int> A(len, 0), B(len, 0);
        for (int i = 0; i < len && i < (int)a.size(); ++i) A[i] = a[i];
        for (int i = 0; i < m; ++i) B[i] = b[i];
        ntt(A);
        ntt(B);
        vector<int> C(len);
        for (int i = 0; i < len; ++i) C[i] = (long long)A[i] * B[i] % MOD;
        intt(C);
        vector<int> E(m);
        for (int i = 0; i < m; ++i) E[i] = C[m + i];
        vector<int> E2(len, 0);
        for (int i = 0; i < m; ++i) E2[i] = E[i];
        ntt(E2);
        for (int i = 0; i < len; ++i) E2[i] = (long long)E2[i] * B[i] % MOD;
        intt(E2);
        vector<int> nb(len, 0);
        for (int i = 0; i < m; ++i) nb[i] = b[i];
        for (int i = 0; i < m; ++i) {
            int val = E2[i] ? MOD - E2[i] : 0;
            nb[m + i] = val;
        }
        b.swap(nb);
        m = len;
    }
    b.resize(n);
    return b;
}

vector<int> invnum;

vector<int> poly_log(const vector<int>& a, int n) {
    if (n == 1) return vector<int>(1, 0);
    vector<int> inva = poly_inv(a, n);
    vector<int> der(n - 1);
    for (int i = 1; i < n; ++i) der[i - 1] = (long long)i * a[i] % MOD;
    vector<int> prod = multiply(der, inva, n - 1);
    vector<int> res(n, 0);
    for (int i = 1; i < n; ++i) res[i] = (long long)prod[i - 1] * invnum[i] % MOD;
    return res;
}

vector<int> poly_exp(const vector<int>& h, int n) {
    vector<int> f(1, 1), g(1, 1);
    int m = 1;
    while (m < n) {
        int len = m << 1;

        vector<int> A(len, 0), B(len, 0);
        for (int i = 0; i < m; ++i) A[i] = f[i];
        for (int i = 0; i < m; ++i) B[i] = g[i];
        ntt(A);
        ntt(B);
        vector<int> C(len);
        for (int i = 0; i < len; ++i) C[i] = (long long)A[i] * B[i] % MOD;
        intt(C);
        vector<int> E(m);
        for (int i = 0; i < m; ++i) E[i] = C[m + i];
        vector<int> E2(len, 0);
        for (int i = 0; i < m; ++i) E2[i] = E[i];
        ntt(E2);
        for (int i = 0; i < len; ++i) E2[i] = (long long)E2[i] * B[i] % MOD;
        intt(E2);
        vector<int> g2(len, 0);
        for (int i = 0; i < m; ++i) g2[i] = g[i];
        for (int i = 0; i < m; ++i) g2[m + i] = E2[i] ? MOD - E2[i] : 0;

        vector<int> D(len, 0), G2(len, 0);
        for (int i = 1; i < m; ++i) D[i - 1] = (long long)i * f[i] % MOD;
        for (int i = 0; i < len; ++i) G2[i] = g2[i];
        ntt(D);
        ntt(G2);
        for (int i = 0; i < len; ++i) D[i] = (long long)D[i] * G2[i] % MOD;
        intt(D);

        vector<int> EH(m, 0);
        for (int i = m; i < len; ++i) {
            int ln = (long long)D[i - 1] * invnum[i] % MOD;
            int hi = (i < n ? h[i] : 0);
            int val = hi - ln;
            if (val < 0) val += MOD;
            EH[i - m] = val;
        }

        vector<int> EHpad(len, 0);
        for (int i = 0; i < m; ++i) EHpad[i] = EH[i];
        ntt(EHpad);
        for (int i = 0; i < len; ++i) EHpad[i] = (long long)EHpad[i] * A[i] % MOD;
        intt(EHpad);

        vector<int> fnew(len, 0);
        for (int i = 0; i < m; ++i) fnew[i] = f[i];
        for (int i = 0; i < m; ++i) fnew[m + i] = EHpad[i];

        vector<int> dpad(len, 0);
        for (int i = 0; i < m; ++i) dpad[i] = fnew[m + i];
        ntt(dpad);
        for (int i = 0; i < len; ++i) dpad[i] = (long long)dpad[i] * B[i] % MOD;
        intt(dpad);
        vector<int> tpad(len, 0);
        for (int i = 0; i < m; ++i) tpad[i] = dpad[i];
        ntt(tpad);
        for (int i = 0; i < len; ++i) tpad[i] = (long long)tpad[i] * B[i] % MOD;
        intt(tpad);

        vector<int> gnew(len, 0);
        for (int i = 0; i < m; ++i) gnew[i] = g[i];
        for (int i = 0; i < m; ++i) {
            int val = g2[m + i] - tpad[i];
            if (val < 0) val += MOD;
            gnew[m + i] = val;
        }

        f.swap(fnew);
        g.swap(gnew);
        m = len;
    }
    f.resize(n);
    return f;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    if (k > n) {
        for (int i = 0; i <= n; ++i) {
            if (i) cout << ' ';
            cout << 0;
        }
        cout << '\n';
        return 0;
    }

    int need = max(n + 2, 2);
    vector<int> fac(need), invfac(need);
    fac[0] = 1;
    for (int i = 1; i < need; ++i) fac[i] = (long long)fac[i - 1] * i % MOD;
    invfac[need - 1] = mod_pow(fac[need - 1], MOD - 2);
    for (int i = need - 1; i >= 1; --i) invfac[i - 1] = (long long)invfac[i] * i % MOD;

    int N = n - k + 1;
    int maxLen = 1;
    while (maxLen < N) maxLen <<= 1;
    invnum.assign(maxLen + 1, 0);
    if (maxLen >= 1) invnum[1] = 1;
    for (int i = 2; i <= maxLen; ++i)
        invnum[i] = MOD - (long long)(MOD / i) * invnum[MOD % i] % MOD;

    vector<int> ans(n + 1, 0);

    if (k <= 64) {
        vector<int> w(k + 1, 0);
        for (int j = 1; j <= k; ++j) {
            long long c = (long long)fac[k] * invfac[j] % MOD * invfac[k - j] % MOD;
            int val = (long long)c * invfac[k] % MOD;
            if ((k - j) & 1) val = val ? MOD - val : 0;
            w[j] = val;
        }

        vector<int> pw(k + 1);
        for (int j = 1; j <= k; ++j) pw[j] = j;

        for (int i = 1; i <= n; ++i) {
            long long s = 0;
            for (int j = 1; j <= k; ++j) {
                s += (long long)w[j] * pw[j] % MOD;
                if (s >= (long long)MOD * MOD) s %= MOD;
            }
            ans[i] = (int)(s % MOD);
            for (int j = 1; j <= k; ++j) pw[j] = (long long)pw[j] * j % MOD;
        }
    } else {
        vector<int> f(N);
        for (int i = 0; i < N; ++i) f[i] = invfac[i + 1];

        vector<int> logf = poly_log(f, N);
        vector<int> h(N);
        for (int i = 0; i < N; ++i) h[i] = (long long)(k % MOD) * logf[i] % MOD;

        vector<int> g = poly_exp(h, N);
        int coef = invfac[k];

        for (int i = k; i <= n; ++i)
            ans[i] = (long long)fac[i] * g[i - k] % MOD * coef % MOD;
    }

    for (int i = 0; i <= n; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
