#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, W;
    if (scanf("%d %d", &n, &W) != 2) return 0;
    // dp[j]: best value with capacity exactly at most j (0 = take nothing)
    vector<long long> dp(W + 1, 0), ndp(W + 1, 0), prev(W + 1, 0);
    for (int i = 0; i < n; i++) {
        int v, w, m;
        if (scanf("%d %d %d", &v, &w, &m) != 3) return 0;
        if (w > W) continue;                 // cannot carry even one
        long long cap = W / w;               // useful count limit
        if ((long long)m > cap) m = (int)cap;
        if (m <= 0) continue;
        prev = dp;
        // process one residue class r, r+w, r+2w, ... at a time
        for (int r = 0; r < w && r <= W; r++) {
            deque<int> dq;                   // stores indices t with decreasing key
            int t = 0;
            for (int j = r; j <= W; j += w, t++) {
                long long cur = prev[j] - (long long)t * v;
                while (!dq.empty() &&
                       prev[r + dq.back() * w] - (long long)dq.back() * v <= cur)
                    dq.pop_back();
                dq.push_back(t);
                while (dq.front() < t - m) dq.pop_front();   // at most m copies
                ndp[j] = prev[r + dq.front() * w] - (long long)dq.front() * v + (long long)t * v;
            }
        }
        dp = ndp;
    }
    printf("%lld\n", dp[W]);
    return 0;
}
