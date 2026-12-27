#include <bits/stdc++.h>
using namespace std;

// DP[state][row][k]: number of ways to fill first 'row' rows, with 'k' kings placed, and previous row is 'state'
int main() {
    int N, K;
    cin >> N >> K;

    // Precompute all valid states for a row (no two kings adjacent)
    vector<int> valid_states;
    vector<int> state_kings; // number of kings in each state
    int max_state = 1 << N;
    for (int s = 0; s < max_state; ++s) {
        // Check no two adjacent bits are 1
        if (s & (s << 1)) continue;
        valid_states.push_back(s);
        state_kings.push_back(__builtin_popcount(s));
    }
    int S = valid_states.size();

    // Precompute compatibility between states (no kings attack each other between adjacent rows)
    vector<vector<bool>> compatible(S, vector<bool>(S, true));
    for (int i = 0; i < S; ++i) {
        int s1 = valid_states[i];
        for (int j = 0; j < S; ++j) {
            int s2 = valid_states[j];
            // No king in s1 attacks king in s2
            if (s1 & s2) compatible[i][j] = false; // same column
            if (s1 & (s2 << 1)) compatible[i][j] = false; // left diagonal
            if (s1 & (s2 >> 1)) compatible[i][j] = false; // right diagonal
        }
    }

    // DP
    // dp[row][state][kings]
    vector<vector<vector<long long>>> dp(N + 1, vector<vector<long long>>(S, vector<long long>(K + 1, 0)));
    // Base case: row 0, state 0, 0 kings
    dp[0][0][0] = 1;

    for (int row = 1; row <= N; ++row) {
        for (int i = 0; i < S; ++i) { // current row state
            int curr_state = valid_states[i];
            int curr_kings = state_kings[i];
            for (int j = 0; j < S; ++j) { // previous row state
                if (!compatible[i][j]) continue;
                for (int k = 0; k + curr_kings <= K; ++k) {
                    dp[row][i][k + curr_kings] += dp[row - 1][j][k];
                }
            }
        }
    }

    long long ans = 0;
    for (int i = 0; i < S; ++i) {
        ans += dp[N][i][K];
    }
    cout << ans << endl;
    return 0;
}
