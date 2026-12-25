#include <bits/stdc++.h>
using namespace std;

// Structure to represent a player: label and rating
struct Player {
    int label; // 1-based label
    int rating;
};

int main() {
    int N;
    cin >> N;
    int num_players = 1 << N;
    vector<Player> players(num_players);
    for (int i = 0; i < num_players; ++i) {
        int a;
        cin >> a;
        players[i] = {i + 1, a};
    }

    // Simulate the tournament
    vector<Player> current = players;
    while (current.size() > 2) {
        vector<Player> next;
        for (size_t i = 0; i < current.size(); i += 2) {
            // The player with higher rating wins
            if (current[i].rating > current[i + 1].rating) {
                next.push_back(current[i]);
            } else {
                next.push_back(current[i + 1]);
            }
        }
        current = next;
    }

    // Now only two players remain: they play the final
    // The one with lower rating is the runner-up
    if (current[0].rating > current[1].rating) {
        cout << current[1].label << endl;
    } else {
        cout << current[0].label << endl;
    }

    return 0;
}
