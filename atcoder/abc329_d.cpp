#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> A(M);
    for (int i = 0; i < M; ++i) {
        cin >> A[i];
    }

    // votes[i]: number of votes for candidate i (1-based)
    vector<int> votes(N + 1, 0);

    int max_votes = 0;
    int winner = 1; // candidate number with current max votes (smallest in case of tie)

    for (int i = 0; i < M; ++i) {
        int cand = A[i];
        votes[cand]++;

        if (votes[cand] > max_votes) {
            max_votes = votes[cand];
            winner = cand;
        } else if (votes[cand] == max_votes && cand < winner) {
            winner = cand;
        }
        cout << winner << '\n';
    }

    return 0;
}
