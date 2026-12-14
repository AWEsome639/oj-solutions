#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;

int main() {
    string nstr;
    int k;
    if (!(cin >> nstr >> k)) return 0;
    int n = k;
    vector<vector<long long>> A(n, vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            long long x; cin >> x;
            x %= MOD; if (x < 0) x += MOD;
            A[i][j] = x;
        }
    // Faddeev-LeVerrier: charpoly det(lambda I - A) = lambda^n + c[1] lambda^{n-1}+...+c[n]
    vector<long long> inv(n + 1, 1);
    for (int i = 2; i <= n; ++i) inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    vector<long long> c(n + 1, 0);
    vector<vector<long long>> B(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) B[i][i] = 1;
    for (int step = 1; step <= n; ++step) {
        vector<vector<long long>> C(n, vector<long long>(n, 0));
        long long tr = 0;
        for (int i = 0; i < n; ++i) {
            for (int t = 0; t < n; ++t) {
                long long a = A[i][t];
                if (!a) continue;
                const vector<long long> &Bt = B[t];
                for (int j = 0; j < n; ++j) {
                    C[i][j] += a * Bt[j] % MOD;
                    if (C[i][j] >= MOD) C[i][j] -= MOD;
                }
            }
        }
        for (int i = 0; i < n; ++i) tr += C[i][i];
        tr %= MOD;
        long long ck = (MOD - tr) % MOD * inv[step] % MOD;
        c[step] = ck;
        for (int i = 0; i < n; ++i) {
            C[i][i] += ck;
            if (C[i][i] >= MOD) C[i][i] -= MOD;
        }
        B.swap(C);
    }
    // x^n = sum_{j=0}^{n-1} coef[j] x^j, coef[n-t] = -c[t]
    vector<long long> coef(n, 0);
    for (int t = 1; t <= n; ++t) coef[n - t] = (MOD - c[t]) % MOD;
    int sz = n;
    auto polyMul = [&](const vector<long long> &a, const vector<long long> &b) -> vector<long long> {
        vector<long long> tmp(2 * sz - 1, 0);
        for (int i = 0; i < sz; ++i) {
            if (!a[i]) continue;
            long long ai = a[i];
            for (int j = 0; j < sz; ++j) {
                if (!b[j]) continue;
                tmp[i + j] = (tmp[i + j] + ai * b[j]) % MOD;
            }
        }
        for (int d = 2 * sz - 2; d >= sz; --d) {
            long long t = tmp[d];
            if (!t) continue;
            int base = d - sz;
            for (int j = 0; j < sz; ++j) {
                if (!coef[j]) continue;
                tmp[base + j] = (tmp[base + j] + t * coef[j]) % MOD;
            }
        }
        vector<long long> r(sz);
        for (int i = 0; i < sz; ++i) r[i] = tmp[i] % MOD;
        return r;
    };
    vector<long long> res(n, 0), base(n, 0);
    res[0] = 1;
    if (n == 1) base[0] = coef[0];
    else base[1] = 1;
    for (size_t i = 0; i < nstr.size(); ++i) {
        res = polyMul(res, res);
        if (nstr[i] == '1') res = polyMul(res, base);
    }
    // result matrix = sum res[i] A^i via Horner
    vector<vector<long long>> R(n, vector<long long>(n, 0));
    bool first = true;
    for (int i = n - 1; i >= 0; --i) {
        if (!first) {
            vector<vector<long long>> T(n, vector<long long>(n, 0));
            for (int a = 0; a < n; ++a) {
                for (int b = 0; b < n; ++b) {
                    long long x = R[a][b];
                    if (!x) continue;
                    const vector<long long> &Ab = A[b];
                    vector<long long> &Ta = T[a];
                    for (int j = 0; j < n; ++j) {
                        Ta[j] += x * Ab[j] % MOD;
                        if (Ta[j] >= MOD) Ta[j] -= MOD;
                    }
                }
            }
            R.swap(T);
        }
        first = false;
        long long ri = res[i];
        if (ri) {
            for (int j = 0; j < n; ++j) {
                R[j][j] += ri;
                if (R[j][j] >= MOD) R[j][j] -= MOD;
            }
        }
    }
    string out;
    out.reserve((size_t)n * n * 11);
    char buf[24];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j) out += ' ';
            long long x = R[i][j];
            int len = 0;
            if (x == 0) buf[len++] = '0';
            else { while (x) { buf[len++] = (char)('0' + x % 10); x /= 10; } }
            while (len--) out += buf[len];
        }
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
