#include <bits/stdc++.h>
using namespace std;

// Check if a word is an English word (all lowercase letters)
bool is_english(const string& word) {
    for (char c : word) {
        if (c < 'a' || c > 'z') return false;
    }
    return !word.empty();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    string dummy;
    getline(cin, dummy); // consume the rest of the line after T

    while (T--) {
        int N;
        cin >> N;
        getline(cin, dummy); // consume the rest of the line after N

        string line;
        getline(cin, line);

        vector<string> words;
        stringstream ss(line);
        string word;
        int english_idx = -1;
        int idx = 0;

        while (ss >> word) {
            if (is_english(word)) {
                english_idx = idx;
            }
            words.push_back(word);
            ++idx;
        }

        // If no English word or all are English (should be at most one English word)
        if (english_idx == -1 || words.size() == 1) {
            for (int i = 0; i < (int)words.size(); ++i) {
                if (i) cout << ' ';
                cout << words[i];
            }
            cout << '\n';
            continue;
        }

        // Output: words after English, then English, then words before English
        for (int i = english_idx + 1; i < (int)words.size(); ++i) {
            cout << words[i] << ' ';
        }
        cout << words[english_idx];
        for (int i = 0; i < english_idx; ++i) {
            cout << ' ' << words[i];
        }
        cout << '\n';
    }
    return 0;
}
