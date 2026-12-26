#include <bits/stdc++.h>
using namespace std;

// This program maintains the scores of N players, and after each of T updates,
// outputs the number of distinct scores among all players.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;

    vector<int> A(T);
    vector<int> B(T);
    for (int i = 0; i < T; ++i) {
        cin >> A[i] >> B[i];
        --A[i]; // 0-based index
    }

    vector<long long> score(N, 0); // current score of each player
    unordered_map<long long, int> cnt; // score value -> number of players with that score

    // Initially, all scores are 0
    cnt[0] = N;

    for (int i = 0; i < T; ++i) {
        int idx = A[i];
        long long old_score = score[idx];
        long long new_score = old_score + B[i];

        // Decrease count of old_score
        cnt[old_score]--;
        if (cnt[old_score] == 0) {
            cnt.erase(old_score);
        }

        // Increase count of new_score
        cnt[new_score]++;
        score[idx] = new_score;

        cout << cnt.size() << '\n';
    }

    return 0;
}
