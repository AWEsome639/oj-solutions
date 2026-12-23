#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    // dp[0] and dp[1] represent the minimum cost for the two states of the XOR sum
    const int INF = 1000000000;
    int dp[2] = {0, INF};

    // Process the string from right to left
    for (int i = N - 1; i >= 0; --i) {
        int b = (s[i] == 'B'); // b is 1 if the character is 'B', otherwise 0
        int ndp[2] = {INF, INF};

        // Transition for each state
        for (int s = 0; s < 2; ++s) {
            for (int x = 0; x < 2; ++x) { // x is the choice to flip the prefix or not
                int s2 = s ^ x; // New state after flipping
                int cost_add = x + (b ^ s2); // Cost of this operation
                ndp[s2] = min(ndp[s2], dp[s] + cost_add); // Update the new dp state
            }
        }

        // Update dp with ndp
        dp[0] = ndp[0];
        dp[1] = ndp[1];
    }

    // The answer is the minimum cost to reach a state where all are 'A'
    cout << min(dp[0], dp[1]) << '\n';

    return 0;
}
