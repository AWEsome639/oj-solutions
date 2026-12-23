#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<long long>> fare(N, vector<long long>(M));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> fare[i][j];
        }
    }

    const long long INF = (1LL << 60);
    vector<long long> dp(M), ndp(M);

    for (int j = 0; j < M; ++j) {
        dp[j] = fare[0][j];
    }

    for (int i = 1; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            long long best = INF;
            for (int p = max(0, j - 1); p <= min(M - 1, j + 1); ++p) {
                best = min(best, dp[p]);
            }
            ndp[j] = best + fare[i][j];
        }
        dp.swap(ndp);
    }

    cout << *min_element(dp.begin(), dp.end()) << '\n';
    return 0;
}
