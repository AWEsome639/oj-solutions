#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    if (!(cin >> n >> t)) return 0;
    vector<vector<int>> seqs(t);
    int maxLen = 0;
    for (int i = 0; i < t; i++) {
        int m;
        cin >> m;
        seqs[i].resize(m);
        for (int j = 0; j < m; j++) cin >> seqs[i][j];
        maxLen = max(maxLen, m);
    }
    vector<int> powN(maxLen + 1, 1);
    int base = n % 10000;
    for (int i = 1; i <= maxLen; i++) powN[i] = (int)((long long)powN[i - 1] * base % 10000);
    for (int k = 0; k < t; k++) {
        const vector<int> &a = seqs[k];
        int m = (int)a.size();
        vector<int> pi(m, 0);
        for (int i = 1; i < m; i++) {
            int j = pi[i - 1];
            while (j > 0 && a[i] != a[j]) j = pi[j - 1];
            if (a[i] == a[j]) j++;
            pi[i] = j;
        }
        int ans = 0;
        int len = m;
        while (len > 0) {
            ans = (ans + powN[len]) % 10000;
            len = pi[len - 1];
        }
        cout << setw(4) << setfill('0') << ans << "\n";
    }
    return 0;
}
