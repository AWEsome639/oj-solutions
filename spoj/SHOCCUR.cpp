#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    string S;
    cin >> S;
    vector<vector<int>> pc(26, vector<int>(n + 1, 0));
    for (int i = 0; i < n; ++i) {
        for (int c = 0; c < 26; ++c) {
            pc[c][i + 1] = pc[c][i];
        }
        pc[S[i] - 'a'][i + 1]++;
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        int mx = 0, mxi = 0;
        for (int c = 0; c < 26; ++c) {
            int cnt = pc[c][r] - pc[c][l - 1];
            if (cnt > mx || (cnt == mx && c < mxi)) {
                mx = cnt;
                mxi = c;
            }
        }
        cout << char('a' + mxi) << " " << mx << '\n';
    }
    return 0;
}