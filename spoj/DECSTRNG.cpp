#include <bits/stdc++.h>
// DECSTRNG - Decreasing Strings
// For each K, construct minimal length, lex earliest string with exactly K descents

using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int K;
        cin >> K;
        if (K == 0) { cout << "a\n"; continue; }
        // Minimal number of runs
        int m = (K + 24) / 25;
        // Descents in first run
        int d = K - 25 * (m - 1);
        // First run: from 'a'+d down to 'a'
        string res;
        for (int i = d; i >= 0; --i)
            res += char('a' + i);
        // Append (m-1) full runs: "zyxwvutsrqponmlkjihgfedcba"
        string full = "zyxwvutsrqponmlkjihgfedcba";
        for (int i = 1; i < m; ++i)
            res += full;
        cout << res << '\n';
    }
    return 0;
}
