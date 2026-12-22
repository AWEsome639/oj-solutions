#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int l, c, h, w;
        cin >> l >> c >> h >> w;

        string sep(1 + c * (w + 1), '*');
        string cont = "*";
        string dots(w, '.');
        for (int i = 0; i < c; ++i) cont += dots + "*";

        for (int row = 0; row < l; ++row) {
            cout << sep << '\n';
            for (int i = 0; i < h; ++i)
                cout << cont << '\n';
        }
        cout << sep << '\n';
        if (t) cout << '\n';
    }
    return 0;
}