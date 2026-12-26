#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; tc++) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<int> a(N + 1);
        for (int i = 1; i <= N; i++) scanf("%d", &a[i]);
        vector<vector<unsigned char> > dp(N + 1, vector<unsigned char>(K + 1, 0));
        dp[0][0] = 1;
        for (int i = 1; i <= N; i++) {
            for (int s = 0; s <= K; s++) {
                unsigned char ok = dp[i - 1][s];
                if (!ok && s >= a[i]) {
                    if (i == 1) ok = (s == a[i]);
                    else ok = dp[i - 2][s - a[i]];
                }
                dp[i][s] = ok;
            }
        }
        int best = 0;
        for (int s = K; s >= 0; s--) {
            if (dp[N][s]) { best = s; break; }
        }
        out += "Scenario #";
        out += to_string(tc);
        out += ": ";
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
