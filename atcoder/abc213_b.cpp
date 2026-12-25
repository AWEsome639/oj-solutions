#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of players
    int N;
    cin >> N;
    // Vector to store (score, player number)
    vector<pair<int, int>> players(N);
    for (int i = 0; i < N; ++i) {
        int score;
        cin >> score;
        players[i] = make_pair(score, i + 1); // Store 1-based index
    }
    // Sort by score ascending
    sort(players.begin(), players.end());
    // The booby prize goes to the player ranked second from the bottom,
    // i.e. with the second highest score (ascending order index N-2).
    cout << players[N - 2].second << endl;
    return 0;
}
