#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G = 3;

int mod_pow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

vector<int> inv_num;

void init_inv(int n) {
    inv_num.assign(n + 1, 0);
    if (n >= 1) inv_num[1] = 1;
    for (int i = 2; i <= n; i++) {
        inv_num[i] = (int)(MOD - (long long)(MOD / i) * inv_num[MOD % i] % MOD);
    }
}

namespace NTT {
    vector<int> rev;
    vector<int> roots{0, 1};

    void ntt(vector<int>& a, bool invert) {
        int n = (int)a.size();
        if (n == 1) return;

        if ((int)rev.size() != n) {
            rev.assign(n, 0);
            int lg = 0;
            while ((1 << lg) < n) lg++;
            for (int i = 1; i < n; i++) {
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
            }
        }

        for (int i = 0; i < n; i++) {
            if (i < rev[i]) swap(a[i], a[rev[i]]);
        }

        if ((int)roots.size() < n) {
            int k = 0;
            while ((1 << k) < (int)roots.size()) k++;
            roots.resize(n);
            while ((1 << k) < n) {
                int e = mod_pow(G, (MOD - 1) >> (k + 1));
                for (int i = 1 << (k - 1); i < (1 << k); i++) {
                    roots[2 * i] = roots[i];
                    roots[2 * i + 1] = (int)((long long)roots[i] * e % MOD);
                }
                k++;
            }
        }

        for (int len = 1; len < n; len <<= 1) {
            for (int i = 0; i < n; i += (len << 1)) {
                for (int j = 0; j < len; j++) {
                    int u = a[i + j];
                    int v = (int)((long long)a[i + j + len] * roots[len + j] % MOD);
                    int x = u + v;
                    if (x >= MOD) x -= MOD;
                    int y = u - v;
                    if (y < 0) y += MOD;
                    a[i + j] = x;
                    a[i + j + len] = y;
                }
            }
        }

        if (invert) {
            reverse(a.begin() + 1, a.end());
            int inv_n = mod_pow(n, MOD - 2);
            for (int& x : a) x = (int)((long long)x * inv_n % MOD);
        }
    }
}

vector<int> multiply(const vector<int>& a, const vector<int>& b, int limit) {
    if (a.empty() || b.empty() || limit <= 0) return vector<int>();
    int need = (int)a.size() + (int)b.size() - 1;
    if (need > limit) need = limit;

    if (min(a.size(), b.size()) <= 48) {
        vector<int> res(need, 0);
        for (int i = 0; i < (int)a.size() && i < need; i++) {
            if (a[i] == 0) continue;
            int maxj = min((int)b.size(), need - i);
            for (int j = 0; j < maxj; j++) {
                res[i + j] = (res[i + j] + (long long)a[i] * b[j]) % MOD;
            }
        }
        return res;
    }

    int n = 1;
    while (n < (int)a.size() + (int)b.size() - 1) n <<= 1;
    vector<int> fa(a.begin(), a.end());
    vector<int> fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    NTT::ntt(fa, false);
    NTT::ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    NTT::ntt(fa, true);
    fa.resize(need);
    return fa;
}

vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int len = min(2 * m, n);
        vector<int> f(a.begin(), a.begin() + min((int)a.size(), len));
        vector<int> t = multiply(f, b, len);
        t.resize(len, 0);
        for (int i = 0; i < len; i++) {
            if (t[i] != 0) t[i] = MOD - t[i];
        }
        t[0] += 2;
        if (t[0] >= MOD) t[0] -= MOD;
        b = multiply(b, t, len);
        b.resize(len, 0);
        m = len;
    }
    b.resize(n, 0);
    return b;
}

vector<int> poly_log(const vector<int>& a, int n) {
    if (n == 1) return vector<int>(1, 0);
    int deg = min((int)a.size(), n);
    vector<int> der(max(0, deg - 1), 0);
    for (int i = 1; i < deg; i++) {
        der[i - 1] = (int)((long long)a[i] * i % MOD);
    }
    vector<int> inva = poly_inv(a, n);
    vector<int> prod = multiply(der, inva, n - 1);
    vector<int> res(n, 0);
    for (int i = 0; i < n - 1 && i < (int)prod.size(); i++) {
        res[i + 1] = (int)((long long)prod[i] * inv_num[i + 1] % MOD);
    }
    return res;
}

vector<int> poly_exp(const vector<int>& a, int n) {
    vector<int> b(1, 1);
    int m = 1;
    while (m < n) {
        int len = min(2 * m, n);
        vector<int> lnb = poly_log(b, len);
        vector<int> t(len, 0);
        for (int i = 0; i < len; i++) {
            int ai = (i < (int)a.size() ? a[i] : 0);
            int li = (i < (int)lnb.size() ? lnb[i] : 0);
            int v = ai - li;
            if (v < 0) v += MOD;
            t[i] = v;
        }
        t[0]++;
        if (t[0] >= MOD) t[0] -= MOD;
        b = multiply(b, t, len);
        b.resize(len, 0);
        m = len;
    }
    b.resize(n, 0);
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string K;
    if (!(cin >> n >> K)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int pos = 0;
    while (pos < (int)K.size() && K[pos] == '0') pos++;
    if (pos == (int)K.size()) K = "0";
    else K = K.substr(pos);

    auto print_zero = [&]() {
        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << 0;
        }
        cout << '\n';
    };

    if (K == "0") {
        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << (i == 0 ? 1 : 0);
        }
        cout << '\n';
        return 0;
    }

    int first = 0;
    while (first < n && a[first] == 0) first++;
    if (first == n) {
        print_zero();
        return 0;
    }

    long long k_mod_p = 0;
    long long k_mod_p1 = 0;
    long long k_cap = 0;
    for (char c : K) {
        int d = c - '0';
        k_mod_p = (k_mod_p * 10 + d) % MOD;
        k_mod_p1 = (k_mod_p1 * 10 + d) % (MOD - 1);
        if (k_cap <= n) {
            k_cap = k_cap * 10 + d;
            if (k_cap > n) k_cap = (long long)n + 1;
        }
    }

    if (first > 0 && k_cap > (long long)(n - 1) / first) {
        print_zero();
        return 0;
    }

    int shift = first * (int)k_cap;
    int m = n - shift;

    init_inv(m + 1);

    vector<int> c(m);
    for (int i = 0; i < m; i++) c[i] = a[first + i];

    int c0 = c[0];
    int inv_c0 = mod_pow(c0, MOD - 2);
    vector<int> d(m);
    for (int i = 0; i < m; i++) {
        d[i] = (int)((long long)c[i] * inv_c0 % MOD);
    }

    vector<int> logd = poly_log(d, m);
    for (int i = 0; i < m; i++) {
        logd[i] = (int)((long long)logd[i] * k_mod_p % MOD);
    }
    vector<int> pw = poly_exp(logd, m);
    int c0k = mod_pow(c0, k_mod_p1);

    vector<int> ans(n, 0);
    for (int i = 0; i < m; i++) {
        ans[shift + i] = (int)((long long)pw[i] * c0k % MOD);
    }

    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}
