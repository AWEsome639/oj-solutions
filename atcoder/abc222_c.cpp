#include <bits/stdc++.h>
using namespace std;

// Structure to store player info: wins, id, and moves
struct Player {
    int wins;
    int id;
    vector<char> moves;
};

// Compare function for sorting players by wins desc, then id asc
bool cmp(const Player& a, const Player& b) {
    if (a.wins != b.wins) return a.wins > b.wins;
    return a.id < b.id;
}

// Judge function: returns 0 for draw, 1 if a wins, 2 if b wins
int judge(char a, char b) {
    if (a == b) return 0;
    if ((a == 'G' && b == 'C') ||
        (a == 'C' && b == 'P') ||
        (a == 'P' && b == 'G')) return 1;
    return 2;
}

int main() {
    int N, M;
    cin >> N >> M;
    int total = 2 * N;
    vector<Player> players(total);
    for (int i = 0; i < total; ++i) {
        string s;
        cin >> s;
        players[i].id = i + 1;
        players[i].wins = 0;
        players[i].moves.assign(s.begin(), s.end());
    }

    // Initial ranking: by id
    vector<int> ranking(total);
    for (int i = 0; i < total; ++i) ranking[i] = i;

    for (int round = 0; round < M; ++round) {
        // For each match
        for (int k = 0; k < N; ++k) {
            int idx1 = ranking[2 * k];
            int idx2 = ranking[2 * k + 1];
            char move1 = players[idx1].moves[round];
            char move2 = players[idx2].moves[round];
            int res = judge(move1, move2);
            if (res == 1) players[idx1].wins++;
            else if (res == 2) players[idx2].wins++;
            // draw: nothing
        }
        // Sort ranking for next round
        sort(ranking.begin(), ranking.end(), [&](int a, int b) {
            if (players[a].wins != players[b].wins)
                return players[a].wins > players[b].wins;
            return players[a].id < players[b].id;
        });
    }

    // Output final ranking
    for (int i = 0; i < total; ++i) {
        cout << players[ranking[i]].id << '\n';
    }
    return 0;
}
