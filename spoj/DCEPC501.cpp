#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
        vector<ll> dp(N + 1, 0);
        for (int i = N - 1; i >= 0; --i) {
            ll take = 0, best = 0;
            for (int x = 1; x <= 3 && i + x <= N; ++x) {
                take += a[i + x - 1];
                int nxt = i + 2 * x;
                if (nxt > N) nxt = N;
                ll cand = take + dp[nxt];
                if (cand > best) best = cand;
            }
            dp[i] = best;
        }
        out += to_string(dp[0]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
