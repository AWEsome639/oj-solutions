#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    struct Test { vector<pair<int,int>> rows; };
    vector<Test> tests(T);
    int maxB = 0, maxW = 0;
    for (int ti = 0; ti < T; ti++) {
        int N; cin >> N;
        vector<int> B(N), W(N);
        for (int i = 0; i < N; i++) cin >> B[i];
        for (int i = 0; i < N; i++) cin >> W[i];
        for (int i = 0; i < N; i++) {
            tests[ti].rows.push_back({B[i], W[i]});
            maxB = max(maxB, B[i]);
            maxW = max(maxW, W[i]);
        }
    }
    int WN = maxW + 1;
    int maxX = maxW + 2;
    int NB = maxB + 1, NW = maxW + 1;
    size_t totalSize = (size_t)NB * NW * maxX;
    vector<long double> F(totalSize, 0.0L);
    auto idx = [&](int b, int w, int x) -> size_t {
        return ((size_t)b * NW + w) * maxX + x;
    };
    for (int w = 0; w <= maxW; w++) F[idx(0, w, w)] = 1.0L;
    vector<long double> suf(maxX + 1, 0.0L);
    for (int b = 1; b <= maxB; b++) {
        for (int wp = 0; wp <= maxW; wp++) {
            const long double* P = &F[idx(b - 1, wp, 0)];
            long double total = 0;
            for (int y = 0; y < maxX; y++) total += P[y];
            if (total == 0) continue;
            suf[maxX] = 0;
            for (int y = maxX - 1; y >= 0; y--) suf[y] = suf[y + 1] + P[y];
            // a = 0
            {
                long double* D = &F[idx(b, wp, 0)];
                D[1] += P[0];
                D[0] += total - P[0];
            }
            // a >= 1
            for (int a = 1; wp + a <= maxW; a++) {
                long double* D = &F[idx(b, wp + a, 0)];
                int thr = max(2, a + 1);
                long double s = (thr < maxX) ? suf[thr] : 0.0L;
                D[a] += s;
                D[a + 1] += total - s;
            }
        }
    }
    cout << fixed << setprecision(6);
    for (int ti = 0; ti < T; ti++) {
        vector<long double> dp(128, 0.0L);
        dp[0] = 1.0L;
        for (auto& rw : tests[ti].rows) {
            int B = rw.first, W = rw.second;
            const long double* P = &F[idx(B, W, 0)];
            long double total = 0;
            for (int x = 0; x < maxX; x++) total += P[x];
            vector<long double> ndp(128, 0.0L);
            for (int i = 0; i < 128; i++) if (dp[i] != 0) {
                for (int x = 0; x < maxX; x++) if (P[x] != 0) {
                    ndp[i ^ x] += dp[i] * (P[x] / total);
                }
            }
            dp.swap(ndp);
        }
        long double ans = 1.0L - dp[0];
        if (ans < 0) ans = 0;
        if (ans > 1) ans = 1;
        cout << (double)ans << '\n';
    }
    return 0;
}
