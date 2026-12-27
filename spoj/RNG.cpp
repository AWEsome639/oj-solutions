#include <bits/stdc++.h>
using namespace std;

long double cdf_irwin_hall(long double t, const vector<long double>& W, int N) {
    long double sumW = 0.0L;
    for (long double w : W) sumW += w;
    if (t <= 0.0L) return 0.0L;
    if (t >= sumW) return 1.0L;
    int M = 1 << N;
    vector<long double> subsetSum(M, 0.0L);
    for (int mask = 1; mask < M; ++mask) {
        int lsb = mask & (-mask);
        int idx = __builtin_ctz(mask); // but we avoid builtin? Actually we can compute manually
        // We'll compute iteratively without builtin
    }
    // Recompute subset sums iteratively
    vector<long double> ss(M, 0.0L);
    for (int mask = 1; mask < M; ++mask) {
        int bit = 0;
        int tmp = mask;
        while ((tmp & 1) == 0) { tmp >>= 1; ++bit; }
        ss[mask] = ss[mask ^ (1 << bit)] + W[bit];
    }
    long double prodW = 1.0L;
    for (long double w : W) prodW *= w;
    long double factN = 1.0L;
    for (int i = 2; i <= N; ++i) factN *= (long double)i;
    long double ans = 0.0L;
    for (int mask = 0; mask < M; ++mask) {
        long double diff = t - ss[mask];
        if (diff > 0.0L) {
            long double term = powl(diff, N);
            int pc = 0;
            int m = mask;
            while (m) { pc += (m & 1); m >>= 1; }
            if (pc % 2 == 0) ans += term;
            else ans -= term;
        }
    }
    ans /= (factN * prodW);
    if (ans < 0.0L) ans = 0.0L;
    if (ans > 1.0L) ans = 1.0L;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    cout << fixed << setprecision(9);
    while (T--) {
        int N;
        long double A, B;
        cin >> N >> A >> B;
        vector<long double> X(N);
        long double S = 0.0L;
        for (int i = 0; i < N; ++i) {
            cin >> X[i];
            S += X[i];
        }
        vector<long double> W(N);
        for (int i = 0; i < N; ++i) W[i] = 2.0L * X[i];
        long double L = A + S;
        long double U = B + S;
        long double cdfU = cdf_irwin_hall(U, W, N);
        long double cdfL = cdf_irwin_hall(L, W, N);
        long double prob = cdfU - cdfL;
        if (prob < 0.0L) prob = 0.0L;
        if (prob > 1.0L) prob = 1.0L;
        cout << (double)prob << "\n";
    }
    return 0;
}
