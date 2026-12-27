#include <bits/stdc++.h>
using namespace std;

// Count words in a line: a word is a consecutive sequence of letters
int count_words(const string& line) {
    int cnt = 0;
    bool in_word = false;
    for (char c : line) {
        if (isalpha(c)) {
            if (!in_word) {
                cnt++;
                in_word = true;
            }
        } else {
            in_word = false;
        }
    }
    return cnt;
}

int main() {
    string line;
    while (getline(cin, line)) {
        cout << count_words(line) << endl;
    }
    return 0;
}
