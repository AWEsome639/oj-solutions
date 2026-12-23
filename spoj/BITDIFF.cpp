#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 10000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        int cnt[32] = {0};
        for (int i = 0; i < N; ++i) {
            long long x;
            scanf("%lld", &x);
            unsigned int v = (unsigned int)x;
            for (int b = 0; b < 32; ++b) if ((v >> b) & 1U) ++cnt[b];
        }
        long long ans = 0;
        for (int b = 0; b < 32; ++b) {
            long long ones = cnt[b], zeros = N - ones;
            ans = (ans + 2LL * ones * zeros) % MOD;
        }
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
