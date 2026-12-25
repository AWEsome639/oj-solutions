#include <bits/stdc++.h>
using namespace std;

// Check if the string has exactly two kinds of characters, each appearing twice
int main() {
    string S;
    cin >> S;
    map<char, int> cnt;
    for (char c : S) {
        cnt[c]++;
    }
    // There must be exactly 2 different characters
    if (cnt.size() != 2) {
        cout << "No" << endl;
        return 0;
    }
    // Each character must appear exactly twice
    for (auto p : cnt) {
        if (p.second != 2) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
