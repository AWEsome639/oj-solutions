#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    if (!(cin >> m >> n)) return 0;
    static int reach[26][26];
    for (int i = 0; i < 26; i++)
        for (int j = 0; j < 26; j++) reach[i][j] = (i == j);
    for (int i = 0; i < m; i++) {
        string a, b;
        cin >> a >> b;
        reach[a[0] - 'a'][b[0] - 'a'] = 1;
    }
    for (int k = 0; k < 26; k++)
        for (int i = 0; i < 26; i++) {
            if (!reach[i][k]) continue;
            for (int j = 0; j < 26; j++)
                if (reach[k][j]) reach[i][j] = 1;
        }
    for (int i = 0; i < n; i++) {
        string x, y;
        cin >> x >> y;
        bool ok = (x.size() == y.size());
        if (ok) {
            for (size_t p = 0; p < x.size(); p++) {
                if (!reach[x[p] - 'a'][y[p] - 'a']) { ok = false; break; }
            }
        }
        cout << (ok ? "yes" : "no") << "\n";
    }
    return 0;
}
