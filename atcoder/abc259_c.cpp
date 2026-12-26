#include <bits/stdc++.h>
using namespace std;

// Function to run-length encode a string
vector<pair<char, int>> run_length(const string& s) {
    vector<pair<char, int>> res;
    int n = s.size();
    int i = 0;
    while (i < n) {
        char c = s[i];
        int cnt = 1;
        while (i + cnt < n && s[i + cnt] == c) ++cnt;
        res.emplace_back(c, cnt);
        i += cnt;
    }
    return res;
}

int main() {
    string S, T;
    cin >> S >> T;

    // Run-length encode both strings
    vector<pair<char, int>> rle_S = run_length(S);
    vector<pair<char, int>> rle_T = run_length(T);

    // If the number of blocks is different, impossible
    if (rle_S.size() != rle_T.size()) {
        cout << "No" << endl;
        return 0;
    }

    // Check each block
    for (size_t i = 0; i < rle_S.size(); ++i) {
        char c1 = rle_S[i].first, c2 = rle_T[i].first;
        int cnt1 = rle_S[i].second, cnt2 = rle_T[i].second;
        // Characters must match
        if (c1 != c2) {
            cout << "No" << endl;
            return 0;
        }
        // If original block is length 1, we cannot insert more
        if (cnt1 == 1) {
            if (cnt2 != 1) {
                cout << "No" << endl;
                return 0;
            }
        } else {
            // If original block is length >=2, we can insert more, but not less
            if (cnt2 < cnt1) {
                cout << "No" << endl;
                return 0;
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
