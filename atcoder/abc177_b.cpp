#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();
    int m = T.size();
    int ans = m; // Maximum possible changes is m

    // Try every possible position where T can be a substring of S
    for (int i = 0; i <= n - m; ++i) {
        int cnt = 0;
        // Count mismatches between S[i..i+m-1] and T[0..m-1]
        for (int j = 0; j < m; ++j) {
            if (S[i + j] != T[j]) cnt++;
        }
        ans = min(ans, cnt);
    }
    cout << ans << endl;
    return 0;
}
