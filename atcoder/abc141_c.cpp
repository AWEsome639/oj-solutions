#include <bits/stdc++.h>
// Fastest-finger-fast quiz scoreboard
// Input: N K Q, then Q lines of A_i (1-based player index)
// Output: For each player, "Yes" if survived, "No" otherwise

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, K, Q;
    cin >> N >> K >> Q;
    vector<int> correct(N, 0); // correct[i]: number of correct answers by player i

    for (int i = 0; i < Q; ++i) {
        int a;
        cin >> a;
        --a; // 0-based index
        ++correct[a];
    }

    for (int i = 0; i < N; ++i) {
        // Each player loses (Q - correct[i]) points
        // Final score: K - (Q - correct[i]) = K - Q + correct[i]
        if (K - Q + correct[i] > 0) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
