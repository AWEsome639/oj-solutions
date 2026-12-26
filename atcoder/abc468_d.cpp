#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    long long ans = 0;
    // For each center, expand palindromes and count those with at most 1 mismatch
    // Odd length palindromes
    for (int c = 0; c < n; c++) {
        int mism = 0;
        for (int r = 0; c - r >= 0 && c + r < n; r++) {
            if (S[c - r] != S[c + r]) mism++;
            if (mism > 1) break;
            ans++;
        }
    }
    // Even length palindromes
    for (int c = 0; c + 1 < n; c++) {
        int mism = 0;
        for (int r = 0; c - r >= 0 && c + 1 + r < n; r++) {
            if (S[c - r] != S[c + 1 + r]) mism++;
            if (mism > 1) break;
            ans++;
        }
    }
    cout << ans << endl;
    return 0;
}
