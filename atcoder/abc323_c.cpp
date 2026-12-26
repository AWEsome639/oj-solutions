#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<int> A(M);
    for (int i = 0; i < M; ++i) cin >> A[i];
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];

    // Precompute current scores for all players
    vector<int> cur_score(N, 0);
    for (int i = 0; i < N; ++i) {
        int sum = 0;
        for (int j = 0; j < M; ++j) {
            if (S[i][j] == 'o') sum += A[j];
        }
        cur_score[i] = sum + (i + 1);
    }

    // For each player
    for (int i = 0; i < N; ++i) {
        // Find the maximum score among other players
        int max_other = 0;
        for (int k = 0; k < N; ++k) {
            if (k == i) continue;
            if (cur_score[k] > max_other) max_other = cur_score[k];
        }
        // If already ahead, need 0
        if (cur_score[i] > max_other) {
            cout << 0 << endl;
            continue;
        }
        // Collect unsolved problem scores
        vector<int> unsolved;
        for (int j = 0; j < M; ++j) {
            if (S[i][j] == 'x') unsolved.push_back(A[j]);
        }
        // Sort descending
        sort(unsolved.rbegin(), unsolved.rend());
        int need = 0;
        int score = cur_score[i];
        for (int s : unsolved) {
            ++need;
            score += s;
            if (score > max_other) break;
        }
        cout << need << endl;
    }
    return 0;
}
