#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of blue cards
    int N;
    cin >> N;
    vector<string> s(N);
    for (int i = 0; i < N; ++i) {
        cin >> s[i];
    }

    // Read number of red cards
    int M;
    cin >> M;
    vector<string> t(M);
    for (int i = 0; i < M; ++i) {
        cin >> t[i];
    }

    // Count occurrences of each string in blue and red cards
    map<string, int> blue_count, red_count;
    for (const string& str : s) {
        blue_count[str]++;
    }
    for (const string& str : t) {
        red_count[str]++;
    }

    // For each string that appears in blue or red cards,
    // calculate the net gain if announced
    int max_score = 0;
    set<string> all_strings;
    for (const auto& p : blue_count) {
        all_strings.insert(p.first);
    }
    for (const auto& p : red_count) {
        all_strings.insert(p.first);
    }
    for (const string& str : all_strings) {
        int score = blue_count[str] - red_count[str];
        if (score > max_score) {
            max_score = score;
        }
    }

    // Output the maximum score (at least 0)
    cout << max_score << endl;
    return 0;
}
