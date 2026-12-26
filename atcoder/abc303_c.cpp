#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input
    int N, M, H, K;
    cin >> N >> M >> H >> K;
    string S;
    cin >> S;

    // Store items' positions in a set of pairs
    set<pair<int, int>> items;
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        items.emplace(x, y);
    }

    // Current position
    int x = 0, y = 0;
    int health = H;

    // Direction mapping
    for (int i = 0; i < N; ++i) {
        // Move
        if (S[i] == 'R') ++x;
        else if (S[i] == 'L') --x;
        else if (S[i] == 'U') ++y;
        else if (S[i] == 'D') --y;

        // Consume 1 health
        --health;

        // If health < 0, collapse
        if (health < 0) {
            cout << "No\n";
            return 0;
        }

        // If there is an item at (x, y) and health < K, consume it
        auto it = items.find({x, y});
        if (it != items.end() && health < K) {
            health = K;
            items.erase(it);
        }
    }

    cout << "Yes\n";
    return 0;
}
