#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> cnt(26,0);
        for (int i = 0; i < n; ++i) {
            string s; cin >> s;
            for (char c : s) cnt[c - 'a']++;
        }
        bool ok = true;
        for (int x : cnt) {
            if (x % n != 0) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
}