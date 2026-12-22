#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    for(int tc = 0; tc < t; ++tc) {
        int l, c;
        cin >> l >> c;
        int w = 1 + 3*c;
        string sep(w, '*');
        string in;
        in += '*';
        for(int i = 0; i < c; ++i) in += "..*";
        if(tc) cout << '\n';
        for(int i = 0; i < l; ++i) {
            cout << sep << '\n';
            cout << in << '\n';
            cout << in << '\n';
        }
        cout << sep << '\n';
    }
    return 0;
}