#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        vector<int> perm(26);
        for (int i = 0; i < 26; ++i) {
            perm[i] = s[i] - 'A';
        }

        vector<bool> visited(26, false);
        vector<int> cnt(27, 0); // cnt[L] = number of cycles of length L

        for (int i = 0; i < 26; ++i) {
            if (!visited[i]) {
                int len = 0;
                int cur = i;
                while (!visited[cur]) {
                    visited[cur] = true;
                    cur = perm[cur];
                    ++len;
                }
                cnt[len]++;
            }
        }

        bool ok = true;
        for (int L = 2; L <= 26; L += 2) {
            if (cnt[L] % 2 != 0) {
                ok = false;
                break;
            }
        }

        cout << (ok ? "Yes" : "No") << '\n';
    }

    return 0;
}
