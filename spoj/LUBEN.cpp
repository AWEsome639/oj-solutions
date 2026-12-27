#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long H;
    cin >> N >> H;

    vector<string> mat(N);
    for (int i = 0; i < N; ++i) cin >> mat[i];

    vector<int> deg(N, 0);
    vector<uint32_t> adj(N, 0);
    long long Dsum = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (mat[i][j] == '1') {
                deg[i]++;
                adj[i] |= (1u << j);
            }
        }
        Dsum += deg[i];
    }

    long long ans = deg[0]; // class 1

    if (H == 1) {
        cout << ans << "\n";
        return 0;
    }

    // step mask: b -> A*b over GF(2)
    auto stepMask = [&](uint32_t m) -> uint32_t {
        uint32_t nm = 0;
        for (int i = 0; i < N; ++i) {
            if (__builtin_popcount(adj[i] & m) & 1) nm |= (1u << i);
        }
        return nm;
    };
    auto weight = [&](uint32_t m) -> long long {
        long long w = 0;
        for (int i = 0; i < N; ++i) {
            if (m & (1u << i)) w += deg[i];
        }
        return w;
    };

    uint32_t mask = stepMask(1u); // b(2) from b(1)=e0
    long long curSum = 0; // sum of class totals for t=2..t-1
    long long t = 2;
    unordered_map<uint32_t, pair<long long, long long>> seen; // state mask -> (t_first, curSum before t_first)

    while (t <= H) {
        auto it = seen.find(mask);
        if (it != seen.end()) {
            long long t0 = it->second.first;
            long long sumBefore = it->second.second;
            long long cycleLen = t - t0;
            long long cycleSum = curSum - sumBefore;
            long long rem = H - t + 1;
            long long q = rem / cycleLen;
            if (q > 0) {
                curSum += q * cycleSum;
                t += q * cycleLen;
                seen.clear();
                continue;
            }
        } else {
            seen[mask] = {t, curSum};
        }
        curSum += 2 * Dsum - weight(mask);
        if (t == H) break;
        mask = stepMask(mask);
        t++;
    }

    ans += curSum; // sum over t=2..H of (2*Dsum - weight(b(t)))
    cout << ans << "\n";
    return 0;
}
