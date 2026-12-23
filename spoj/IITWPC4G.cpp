#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static int n;
static void matmul(const vector<int> &A, const vector<int> &B, vector<int> &C) {
    static vector<int> BT;
    BT.assign(n * n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            BT[j * n + i] = B[i * n + j];
    for (int i = 0; i < n; ++i) {
        const int *arow = &A[i * n];
        for (int j = 0; j < n; ++j) {
            const int *brow = &BT[j * n];
            unsigned long long s = 0;
            int l = 0;
            for (; l + 8 <= n; l += 8) {
                for (int t = 0; t < 8; ++t) s += (unsigned long long)arow[l + t] * brow[l + t];
                s %= MOD;
            }
            for (; l < n; ++l) s += (unsigned long long)arow[l] * brow[l];
            C[i * n + j] = (int)(s % MOD);
        }
    }
}
static void matvec(const vector<int> &A, const vector<int> &v, vector<int> &res) {
    for (int i = 0; i < n; ++i) {
        const int *arow = &A[i * n];
        unsigned long long s = 0;
        int l = 0;
        for (; l + 8 <= n; l += 8) {
            for (int t = 0; t < 8; ++t) s += (unsigned long long)arow[l + t] * v[l + t];
            s %= MOD;
        }
        for (; l < n; ++l) s += (unsigned long long)arow[l] * v[l];
        res[i] = (int)(s % MOD);
    }
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int k;
        long long m;
        scanf("%d %d %lld", &n, &k, &m);
        vector<int> v(n);
        for (int i = 0; i < n; ++i) {
            long long x;
            scanf("%lld", &x);
            x %= MOD;
            if (x < 0) x += MOD;
            v[i] = (int)x;
        }
        vector<int> S(n * n, 0);
        for (int i = 0; i < n; ++i) {
            int src = i ^ 1;
            for (int cnt = 0; cnt < k; ++cnt) {
                int j = (src + cnt) % n;
                int &cell = S[i * n + j];
                if (cnt & 1) { if (--cell < 0) cell += MOD; }
                else { if (++cell >= MOD) cell -= MOD; }
            }
        }
        vector<int> base = S, tmp(n * n), nv(n);
        int e = 0;
        while (m > 0) {
            if (m & 1LL) {
                matvec(base, v, nv);
                v.swap(nv);
            }
            m >>= 1;
            if (m > 0) {
                matmul(base, base, tmp);
                base.swap(tmp);
            }
            ++e;
        }
        for (int i = 0; i < n; ++i) {
            out += to_string(v[i]);
            out.push_back(i + 1 < n ? ' ' : '\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
