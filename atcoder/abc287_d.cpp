#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S, T;
    cin >> S >> T;

    int n = (int)S.size();
    int m = (int)T.size();

    // pref[i] = 1 if S[0..i-1] matches T[0..i-1]
    vector<int> pref(m + 1, 1);
    for (int i = 0; i < m; i++) {
        if (S[i] != '?' && T[i] != '?' && S[i] != T[i]) {
            pref[i + 1] = 0;
        }
        pref[i + 1] &= pref[i];
    }

    // suff[i] = 1 if S[n-(m-i)..n-1] matches T[i..m-1]
    vector<int> suff(m + 1, 1);
    for (int i = m - 1; i >= 0; i--) {
        if (S[n - (m - i)] != '?' && T[i] != '?' && S[n - (m - i)] != T[i]) {
            suff[i] = 0;
        }
        suff[i] &= suff[i + 1];
    }

    for (int x = 0; x <= m; x++) {
        if (pref[x] && suff[x]) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
