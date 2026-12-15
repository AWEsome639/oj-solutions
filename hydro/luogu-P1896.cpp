#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> masks;
    vector<int> kingCount;

    for (int mask = 0; mask < (1 << N); ++mask) {
        if (mask & (mask << 1)) continue;

        masks.push_back(mask);

        int cnt = 0;
        int x = mask;
        while (x > 0) {
            cnt += x & 1;
            x >>= 1;
        }
        kingCount.push_back(cnt);
    }

    int M = static_cast<int>(masks.size());
    vector<vector<int>> compatible(M);

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < M; ++j) {
            int a = masks[i];
            int b = masks[j];

            if ((a & b) == 0 &&
                (a & (b << 1)) == 0 &&
                (b & (a << 1)) == 0) {
                compatible[i].push_back(j);
            }
        }
    }

    vector<vector<long long>> dp(M, vector<long long>(K + 1, 0));

    int zeroIndex = 0;
    for (int i = 0; i < M; ++i) {
        if (masks[i] == 0) {
            zeroIndex = i;
            break;
        }
    }

    dp[zeroIndex][0] = 1;

    for (int row = 0; row < N; ++row) {
        vector<vector<long long>> ndp(M, vector<long long>(K + 1, 0));

        for (int prev = 0; prev < M; ++prev) {
            for (int used = 0; used <= K; ++used) {
                long long ways = dp[prev][used];
                if (ways == 0) continue;

                for (int cur : compatible[prev]) {
                    int nextUsed = used + kingCount[cur];
                    if (nextUsed <= K) {
                        ndp[cur][nextUsed] += ways;
                    }
                }
            }
        }

        dp.swap(ndp);
    }

    long long answer = 0;
    for (int i = 0; i < M; ++i) {
        answer += dp[i][K];
    }

    cout << answer << '\n';
    return 0;
}
