#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while(t--) {
        int n, m; cin >> n >> m;
        int s = 0, x;
        for(int i = 0; i < n; ++i) {
            cin >> x;
            s += x;
        }
        cout << (s == m ? "YES" : "NO") << '\n';
    }
    return 0;
}