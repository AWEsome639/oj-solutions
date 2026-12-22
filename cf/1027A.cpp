#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; string s;
        cin >> n >> s;
        bool ok = true;
        for (int i = 0; i < n/2; ++i) {
            int diff = abs(s[i] - s[n-1-i]);
            if (diff != 0 && diff != 2) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}