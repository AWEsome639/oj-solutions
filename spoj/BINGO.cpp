#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string word;
    char ch;
    set<string> current;
    long long total = 0, games = 0;

    while (cin.get(ch)) {
        if (isalpha(static_cast<unsigned char>(ch))) {
            word.push_back(tolower(static_cast<unsigned char>(ch)));
        } else {
            if (!word.empty()) {
                if (word == "bullshit") {
                    total += static_cast<long long>(current.size());
                    games++;
                    current.clear();
                } else {
                    current.insert(word);
                }
                word.clear();
            }
        }
    }

    // process final word if input ended without separator
    if (!word.empty()) {
        if (word == "bullshit") {
            total += static_cast<long long>(current.size());
            games++;
            current.clear();
        }
        word.clear();
    }

    long long g = 1;
    long long a = total, b = games;
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    g = a;

    cout << total / g << " / " << games / g << "\n";
    return 0;
}
