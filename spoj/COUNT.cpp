#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<pair<int,int>> qs;
    int N, K;
    int maxN = 0;
    while (scanf("%d %d", &N, &K) == 2) {
        if (N == 0 && K == 0) break;
        qs.push_back({N, K});
        if (N > maxN) maxN = N;
    }
    if (qs.empty()) return 0;
    int W = maxN + 1;
    vector<unsigned short> dp((size_t)W * W, 0);
    dp[0] = 1; // dp[0][0]
    for (int n = 1; n <= maxN; ++n) {
        size_t base = (size_t)n * W;
        size_t prevBase = (size_t)(n - 1) * W;
        for (int k = 1; k <= n; ++k) {
            int val = dp[prevBase + (k - 1)]; // p(n-1,k-1)
            if (n - k >= 0) val += dp[(size_t)(n - k) * W + k]; // p(n-k,k)
            dp[base + k] = (unsigned short)(val % 1988);
        }
    }
    string out;
    out.reserve(qs.size() * 5);
    for (auto &q : qs) {
        out += to_string((int)dp[(size_t)q.first * W + q.second]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
