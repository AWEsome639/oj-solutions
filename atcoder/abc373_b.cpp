#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;

    // pos[c] = position (1-based) of character c+'A' in S
    int pos[26];
    for (int i = 0; i < 26; ++i) {
        pos[S[i] - 'A'] = i + 1;
    }

    int total = 0;
    // Start at position of 'A'
    int cur = pos[0];
    // For each next letter, move to its position
    for (int i = 1; i < 26; ++i) {
        int nxt = pos[i];
        total += abs(nxt - cur);
        cur = nxt;
    }

    cout << total << endl;
    return 0;
}
