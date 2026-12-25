#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;

    // Check length
    if (S.size() != 8) {
        cout << "No" << endl;
        return 0;
    }

    // Count occurrences
    map<char, int> cnt;
    for (char c : S) cnt[c]++;

    if (cnt['K'] != 1 || cnt['Q'] != 1 || cnt['R'] != 2 || cnt['B'] != 2 || cnt['N'] != 2) {
        cout << "No" << endl;
        return 0;
    }

    // Find B positions
    vector<int> bpos;
    for (int i = 0; i < 8; ++i) {
        if (S[i] == 'B') bpos.push_back(i);
    }
    // B's must be on different parity squares
    if (bpos.size() != 2 || (bpos[0] % 2) == (bpos[1] % 2)) {
        cout << "No" << endl;
        return 0;
    }

    // Find R positions and K position
    vector<int> rpos;
    int kpos = -1;
    for (int i = 0; i < 8; ++i) {
        if (S[i] == 'R') rpos.push_back(i);
        if (S[i] == 'K') kpos = i;
    }
    // K must be between two R's
    if (rpos.size() != 2 || !(rpos[0] < kpos && kpos < rpos[1])) {
        cout << "No" << endl;
        return 0;
    }

    cout << "Yes" << endl;
    return 0;
}
