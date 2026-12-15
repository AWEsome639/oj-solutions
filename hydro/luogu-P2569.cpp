#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, MaxP, W;
    cin >> T >> MaxP >> W;

    vector<int> AP(T + 1), BP(T + 1), AS(T + 1), BS(T + 1);
    for (int i = 1; i <= T; ++i) {
        cin >> AP[i] >> BP[i] >> AS[i] >> BS[i];
    }

    const long long NEG = -(1LL << 60);
    vector<vector<long long>> dp(T + 1, vector<long long>(MaxP + 1, NEG));
    dp[0][0] = 0;

    for (int i = 1; i <= T; ++i) {
        for (int j = 0; j <= MaxP; ++j) {
            dp[i][j] = dp[i - 1][j];
        }

        int g = i - W - 1;
        if (g < 0) g = 0;

        deque<int> q;
        for (int j = 1; j <= MaxP; ++j) {
            int k = j - 1;
            long long val = (dp[g][k] > NEG / 2)
                                ? dp[g][k] + 1LL * k * AP[i]
                                : NEG;
            while (!q.empty()) {
                int b = q.back();
                long long bv = (dp[g][b] > NEG / 2)
                                   ? dp[g][b] + 1LL * b * AP[i]
                                   : NEG;
                if (bv <= val) {
                    q.pop_back();
                } else {
                    break;
                }
            }
            q.push_back(k);

            while (!q.empty() && q.front() < j - AS[i]) {
                q.pop_front();
            }
            if (!q.empty() && dp[g][q.front()] > NEG / 2) {
                int b = q.front();
                long long cand = dp[g][b] + 1LL * b * AP[i] - 1LL * j * AP[i];
                if (cand > dp[i][j]) dp[i][j] = cand;
            }
        }

        q.clear();
        for (int j = MaxP - 1; j >= 0; --j) {
            int k = j + 1;
            long long val = (dp[g][k] > NEG / 2)
                                ? dp[g][k] + 1LL * k * BP[i]
                                : NEG;
            while (!q.empty()) {
                int b = q.back();
                long long bv = (dp[g][b] > NEG / 2)
                                   ? dp[g][b] + 1LL * b * BP[i]
                                   : NEG;
                if (bv <= val) {
                    q.pop_back();
                } else {
                    break;
                }
            }
            q.push_back(k);

            while (!q.empty() && q.front() > j + BS[i]) {
                q.pop_front();
            }
            if (!q.empty() && dp[g][q.front()] > NEG / 2) {
                int b = q.front();
                long long cand = dp[g][b] + 1LL * b * BP[i] - 1LL * j * BP[i];
                if (cand > dp[i][j]) dp[i][j] = cand;
            }
        }
    }

    cout << dp[T][0] << '\n';
    return 0;
}
