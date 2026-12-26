#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    long long ans = 0;
    // For each middle position j, count pairs (i, k) with i < j < k and S[i] == S[k].
    // For a fixed j, let L[c] = number of occurrences of c before j,
    // R[c] = number of occurrences of c after j. Then contribution is sum over c of L[c]*R[c].
    // We maintain L and R incrementally.
    long long L[26] = {0}, R[26] = {0};
    for (int i = 0; i < n; i++) R[S[i] - 'A']++;
    for (int j = 0; j < n; j++) {
        R[S[j] - 'A']--;
        for (int c = 0; c < 26; c++) ans += L[c] * R[c];
        L[S[j] - 'A']++;
    }
    cout << ans << endl;
    return 0;
}
