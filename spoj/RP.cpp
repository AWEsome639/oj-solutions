#include <bits/stdc++.h>
using namespace std;
static const int MOD = 65521;
static long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
static int det_mod(vector<vector<int>> A) {
    int n = (int)A.size();
    long long res = 1;
    for (int i = 0; i < n; i++) {
        int p = i;
        while (p < n && A[p][i] == 0) p++;
        if (p == n) return 0;
        if (p != i) { swap(A[i], A[p]); res = (MOD - res) % MOD; }
        int piv = A[i][i];
        res = res * piv % MOD;
        long long inv = modpow(piv, MOD - 2);
        for (int r = i + 1; r < n; r++) {
            if (A[r][i] == 0) continue;
            long long f = (long long)A[r][i] * inv % MOD;
            for (int c = i; c < n; c++) {
                A[r][c] = (A[r][c] - f * A[i][c]) % MOD;
                if (A[r][c] < 0) A[r][c] += MOD;
            }
        }
    }
    return (int)res;
}
static int spanningTrees(int k, long long n) {
    if (n == 1) return 1;
    int N = (int)(n - 1);
    vector<vector<int>> A(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) {
        long long lo = max(0LL, (long long)i - k);
        long long hi = min(n - 1, (long long)i + k);
        int deg = (int)(hi - lo);
        A[i][i] = deg % MOD;
        for (int j = 0; j < N; j++) {
            if (i != j && llabs((long long)i - j) <= k) A[i][j] = MOD - 1;
        }
    }
    return det_mod(A);
}
static const vector<vector<int>> REC = {
    {},
    {1, 65520},
    {1, 65518, 1, 0},
    {1, 65516, 3, 65518, 5, 65520, 0, 0},
    {1, 65514, 1, 25, 65490, 52, 84, 65221, 84, 52, 65490, 25, 1, 65514, 1, 0, 0, 0},
    {1, 65513, 65516, 32, 65481, 65157, 2349, 2676, 62728, 58217, 15351, 51249, 51547, 32809, 37931, 2295, 35005, 34090, 3072, 20712, 62529, 2992, 44809, 62449, 31431, 30516, 63226, 27590, 32712, 13974, 14272, 50170, 7304, 2793, 62845, 63172, 364, 40, 65489, 5, 8, 65520, 0, 0, 0, 0}
};
static vector<long long> combine(const vector<long long>& A, const vector<long long>& B, const vector<long long>& coef) {
    int L = (int)coef.size() - 1;
    vector<long long> C(2 * L - 1, 0);
    for (int i = 0; i < L; i++) if (A[i])
        for (int j = 0; j < L; j++) if (B[j])
            C[i + j] = (C[i + j] + A[i] * B[j]) % MOD;
    for (int i = 2 * L - 2; i >= L; i--) if (C[i]) {
        long long v = C[i];
        for (int j = 1; j <= L; j++) {
            C[i - j] = (C[i - j] + v * coef[j]) % MOD;
        }
    }
    C.resize(L);
    return C;
}
static int solveRP(int k, long long n) {
    const vector<int>& C = REC[k];
    int L = (int)C.size() - 1;
    vector<long long> coef(L + 1, 0);
    for (int i = 1; i <= L; i++) coef[i] = (MOD - C[i]) % MOD;
    if (n - 1 < L) return spanningTrees(k, n);
    static map<int, vector<long long>> baseCache;
    if (!baseCache.count(k)) {
        vector<long long> base(L);
        for (int i = 0; i < L; i++) base[i] = spanningTrees(k, i + 1);
        baseCache[k] = base;
    }
    const vector<long long>& base = baseCache[k];
    unsigned long long e = (unsigned long long)(n - 1);
    vector<long long> res(L, 0), x(L, 0);
    res[0] = 1;
    if (L == 1) x[0] = coef[1];
    else x[1] = 1;
    while (e > 0) {
        if (e & 1ULL) res = combine(res, x, coef);
        x = combine(x, x, coef);
        e >>= 1ULL;
    }
    long long ans = 0;
    for (int i = 0; i < L; i++) ans = (ans + res[i] * base[i]) % MOD;
    return (int)ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int k;
        unsigned long long n;
        cin >> k >> n;
        cout << solveRP(k, n) << '\n';
    }
    return 0;
}
