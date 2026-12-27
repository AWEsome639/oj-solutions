#include <bits/stdc++.h>
using namespace std;

// DP[state][steps]: number of ways to reach 'state' in 'steps' moves
// state: 1..N (vertex number)
// steps: 1..K (number of moves made, including starting vertex)

int main() {
    while (true) {
        int N, K;
        cin >> N >> K;
        if (N == -1 && K == -1) break;
        int A, B;
        cin >> A >> B;

        // dp[pos][step]: number of ways to reach pos in step moves
        // pos: 1..N
        // step: 1..K
        long long dp[55][55] = {};
        dp[A][0] = 1; // Start at A, 0 moves made

        for (int step = 1; step <= K; ++step) {
            for (int pos = 1; pos <= N; ++pos) {
                // Move from previous vertex (forward)
                int prev1 = pos - 1;
                if (prev1 == 0) prev1 = N;
                // Move from next vertex (backward)
                int prev2 = pos + 1;
                if (prev2 > N) prev2 = 1;
                dp[pos][step] = dp[prev1][step - 1] + dp[prev2][step - 1];
            }
        }
        cout << dp[B][K] << endl;
    }
    return 0;
}
