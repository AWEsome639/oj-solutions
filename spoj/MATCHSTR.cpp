#include <bits/stdc++.h>
using namespace std;

int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size(), m = T.size();
    vector<int> lps(m, 0);
    // Preprocess LPS array for T
    for (int i = 1, len = 0; i < m;) {
        if (T[i] == T[len]) {
            lps[i++] = ++len;
        } else if (len) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    int res = 0;
    for (int i = 0, j = 0; i < n;) {
        if (S[i] == T[j]) {
            i++; j++;
            if (j == m) {
                res++;
                j = lps[j - 1];
            }
        } else if (j) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    cout << res << '\n';
    return 0;
}