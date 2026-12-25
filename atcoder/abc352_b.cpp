#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    string S, T;
    cin >> S >> T;
    vector<int> ans;
    int n = S.size(), m = T.size();
    int i = 0, j = 0;
    // i: index in S, j: index in T
    while (i < n && j < m) {
        if (S[i] == T[j]) {
            // Correctly typed character
            ans.push_back(j + 1); // 1-based position
            ++i;
        }
        ++j;
    }
    // Output the answer
    for (int k = 0; k < ans.size(); ++k) {
        if (k) cout << ' ';
        cout << ans[k];
    }
    cout << '\n';
    return 0;
}
