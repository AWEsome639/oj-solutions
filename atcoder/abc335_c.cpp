#include <bits/stdc++.h>
// ASCII only comments

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    // Store the movement history of the head
    // Each element is a pair (x, y)
    vector<pair<int, int>> head_pos;
    head_pos.reserve(Q + N + 10);

    // Initial positions: (1,0), (2,0), ..., (N,0)
    // So head starts at (1,0)
    int hx = 1, hy = 0;
    head_pos.emplace_back(hx, hy);

    // For each move, we record the new head position
    // For each query, we can find the position of part p by looking back (p-1) moves

    // Read all queries first for fast input
    vector<pair<int, string>> queries(Q);
    for (int i = 0; i < Q; ++i) {
        string s;
        cin >> s;
        if (s == "1") {
            string C;
            cin >> C;
            queries[i] = {1, C};
        } else {
            string p;
            cin >> p;
            queries[i] = {2, p};
        }
    }

    // For output
    vector<pair<int, int>> answers;

    // Process queries
    for (int i = 0; i < Q; ++i) {
        if (queries[i].first == 1) {
            // Move head
            char C = queries[i].second[0];
            if (C == 'R') hx += 1;
            else if (C == 'L') hx -= 1;
            else if (C == 'U') hy += 1;
            else if (C == 'D') hy -= 1;
            head_pos.emplace_back(hx, hy);
        } else {
            // Query position of part p
            int p = stoi(queries[i].second);
            // The head's movement history is head_pos
            // At current time, head_pos.size()-1 moves have been made
            // The position of part p is where the head was (current_time - (p-1)) moves ago
            int idx = (int)head_pos.size() - p;
            // If idx < 0, the part has not reached the head's recorded history yet,
            // but the whole chain has shifted left by (head_pos.size()-1) moves, so
            // its position is the initial position of part (p - moves): (p - moves, 0).
            if (idx >= 0) {
                answers.emplace_back(head_pos[idx]);
            } else {
                int moves = (int)head_pos.size() - 1;
                answers.emplace_back(make_pair(p - moves, 0));
            }
        }
    }

    for (auto &ans : answers) {
        cout << ans.first << " " << ans.second << "\n";
    }

    return 0;
}
