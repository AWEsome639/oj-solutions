#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read the scores for problems A, B, C, D, E
    int score[5];
    for (int i = 0; i < 5; ++i) cin >> score[i];

    // Vector to store (score, name) pairs
    vector<pair<int, string>> participants;

    // For all non-empty subsets of {A,B,C,D,E}
    for (int mask = 1; mask < (1 << 5); ++mask) {
        int sum = 0;
        string name;
        for (int i = 0; i < 5; ++i) {
            if (mask & (1 << i)) {
                sum += score[i];
                name += char('A' + i);
            }
        }
        participants.emplace_back(sum, name);
    }

    // Sort: descending by score, then lexicographically by name
    sort(participants.begin(), participants.end(), [](const pair<int, string>& a, const pair<int, string>& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });

    // Output the names in order
    for (const auto& p : participants) {
        cout << p.second << '\n';
    }

    return 0;
}
