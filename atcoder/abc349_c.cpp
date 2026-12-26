#include <bits/stdc++.h>
using namespace std;

// Try to match T[0..k-1] as a subsequence of S (ignoring case).
static bool matchPrefix(const string &S, const string &T, int k) {
    int p = 0;
    int n = (int)S.size();
    for (int i = 0; i < k; i++) {
        while (p < n && (char)toupper((unsigned char)S[p]) != T[i]) p++;
        if (p == n) return false;
        p++;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S, T;
    if (!(cin >> S)) return 0;
    cin >> T;

    bool ok = false;

    // Method 1: a subsequence of length 3 converted to uppercase.
    if (matchPrefix(S, T, 3)) {
        ok = true;
    }

    // Method 2: a subsequence of length 2 converted to uppercase, then 'X' appended.
    if (!ok && T[2] == 'X' && matchPrefix(S, T, 2)) {
        ok = true;
    }

    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
