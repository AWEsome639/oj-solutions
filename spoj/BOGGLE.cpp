#include <bits/stdc++.h>
using namespace std;

int getWordScore(const string &word) {
    int len = word.size();
    if (len <= 4) return 1;
    if (len == 5) return 2;
    if (len == 6) return 3;
    if (len == 7) return 5;
    return 11;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        cin.ignore(); // Ignore the newline after the number of players
        vector<unordered_set<string>> playerWords(n);
        unordered_map<string, int> wordCount;

        // Read each player's words
        for (int i = 0; i < n; ++i) {
            string line;
            getline(cin, line);
            istringstream iss(line);
            string word;
            while (iss >> word) {
                if (playerWords[i].insert(word).second) { // Insert into player's set
                    wordCount[word]++; // Increment count only if newly inserted
                }
            }
        }

        // Calculate scores for each player
        vector<int> scores(n, 0);
        for (int i = 0; i < n; ++i) {
            for (const string &word : playerWords[i]) {
                if (wordCount[word] == 1) { // Only count words unique to this player
                    scores[i] += getWordScore(word);
                }
            }
        }

        // Find the maximum score
        int maxScore = *max_element(scores.begin(), scores.end());
        cout << maxScore << '\n';
    }

    return 0;
}
