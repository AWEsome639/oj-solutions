#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    cin >> M >> N;
    string S, T;
    cin >> S >> T;

    const int NEG = -1e9;
    // dp[i][j][0]: best length ending with I, using prefixes S[0..i), T[0..j)
    // dp[i][j][1]: best length ending with O
    vector<array<int, 2>> dp((M + 1) * (N + 1), {NEG, NEG});
    auto at = [&](int i, int j) -> array<int, 2>& {
        return dp[i * (N + 1) + j];
    };

    at(0, 0)[0] = NEG;
    at(0, 0)[1] = NEG;

    int ans = 0;

    for (int i = 0; i <= M; ++i) {
        for (int j = 0; j <= N; ++j) {
            int di = at(i, j)[0];
            int do_ = at(i, j)[1];

            // skip S[i]
            if (i < M) {
                at(i + 1, j)[0] = max(at(i + 1, j)[0], di);
                at(i + 1, j)[1] = max(at(i + 1, j)[1], do_);
            }
            // skip T[j]
            if (j < N) {
                at(i, j + 1)[0] = max(at(i, j + 1)[0], di);
                at(i, j + 1)[1] = max(at(i, j + 1)[1], do_);
            }

            // take S[i]
            if (i < M) {
                if (S[i] == 'I') {
                    int cand = (do_ >= 0 ? do_ + 1 : 1);
                    at(i + 1, j)[0] = max(at(i + 1, j)[0], cand);
                } else {
                    if (di >= 0) at(i + 1, j)[1] = max(at(i + 1, j)[1], di + 1);
                }
            }
            // take T[j]
            if (j < N) {
                if (T[j] == 'I') {
                    int cand = (do_ >= 0 ? do_ + 1 : 1);
                    at(i, j + 1)[0] = max(at(i, j + 1)[0], cand);
                } else {
                    if (di >= 0) at(i, j + 1)[1] = max(at(i, j + 1)[1], di + 1);
                }
            }

            ans = max(ans, at(i, j)[0]);
        }
    }

    cout << ans << '\n';
    return 0;
}
// Time: O(MN), Memory: O(MN)
