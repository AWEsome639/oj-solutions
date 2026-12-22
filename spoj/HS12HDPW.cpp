#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<string> tuples(n);
        for (int i = 0; i < n; ++i) cin >> tuples[i];
        string s2; cin >> s2;
        string res;
        for (int i = 0; i < n; ++i) {
            int a = 0, b = 0;
            for (int j = 0; j < 6; ++j) {
                unsigned char ch = tuples[i][j];
                a |= (((ch >> j) & 1) << j);
                b |= (((ch >> ((j + 3) % 6)) & 1) << j);
            }
            res += s2[a];
            res += s2[b];
        }
        cout << res << '\n';
    }
    return 0;
}