#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int m, n, ci, cj;
        cin >> m >> n >> ci >> cj;
        for (int r = 1; r <= m; ++r) {
            for (int c = 1; c <= n; ++c) {
                if (abs(r - ci) == abs(c - cj)) cout << '*';
                else cout << '.';
            }
            cout << '\n';
        }
        if (t) cout << '\n';
    }
    return 0;
}