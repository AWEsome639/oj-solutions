#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    map<string, int> vote_count; // Map to store vote counts for each candidate
    for (int i = 0; i < N; ++i) {
        string name;
        cin >> name;
        ++vote_count[name];
    }
    string winner;
    int max_votes = 0;
    // Find the candidate with the most votes
    for (const auto& p : vote_count) {
        if (p.second > max_votes) {
            max_votes = p.second;
            winner = p.first;
        }
    }
    cout << winner << endl;
    return 0;
}
