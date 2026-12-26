#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    int K;
    string S, T;
    cin >> K >> S >> T;

    // K is always 1 in this problem
    if (S == T) {
        cout << "Yes\n";
        return 0;
    }

    int n = S.size(), m = T.size();

    // If length difference > 1, impossible in 1 op
    if (abs(n - m) > 1) {
        cout << "No\n";
        return 0;
    }

    // Try replace: lengths equal, at most 1 mismatch
    if (n == m) {
        int diff = 0;
        for (int i = 0; i < n; ++i) {
            if (S[i] != T[i]) ++diff;
        }
        if (diff == 1) {
            cout << "Yes\n";
            return 0;
        } else {
            cout << "No\n";
            return 0;
        }
    }

    // Try insert/delete: lengths differ by 1
    // Always make S the shorter string for insert, or longer for delete
    if (n < m) {
        // Try insert into S to get T
        int i = 0, j = 0;
        while (i < n && j < m && S[i] == T[j]) {
            ++i; ++j;
        }
        // Now, try to skip one char in T (insert)
        if (i == n) {
            // All matched so far, only last char extra
            cout << "Yes\n";
            return 0;
        }
        // Try skipping T[j]
        if (S.substr(i) == T.substr(j+1)) {
            cout << "Yes\n";
            return 0;
        } else {
            cout << "No\n";
            return 0;
        }
    } else {
        // n > m, try delete from S to get T
        int i = 0, j = 0;
        while (i < n && j < m && S[i] == T[j]) {
            ++i; ++j;
        }
        if (j == m) {
            // All matched so far, only last char extra
            cout << "Yes\n";
            return 0;
        }
        // Try skipping S[i]
        if (S.substr(i+1) == T.substr(j)) {
            cout << "Yes\n";
            return 0;
        } else {
            cout << "No\n";
            return 0;
        }
    }
}
