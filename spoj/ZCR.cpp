#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char buf[64];
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<long double> P(N);
        for (int i = 0; i < N; ++i) scanf("%Lf", &P[i]);
        vector<long double> dp(K + 1, 0.0L);
        dp[0] = 1.0L;
        for (int i = 0; i < N; ++i) {
            int hi = min(i + 1, K);
            for (int j = hi; j >= 0; --j) {
                long double head = (j > 0) ? dp[j - 1] * P[i] : 0.0L;
                long double tail = dp[j] * (1.0L - P[i]);
                dp[j] = head + tail;
            }
        }
        snprintf(buf, sizeof(buf), "%.10Lf\n", dp[K]);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
