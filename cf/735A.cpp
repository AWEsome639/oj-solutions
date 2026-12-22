#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    int g = -1, t = -1;
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'G') g = i;
        if (s[i] == 'T') t = i;
    }
    int step = (g < t) ? k : -k;
    for (int pos = g; pos >= 0 && pos < n; pos += step) {
        if (s[pos] == '#') break;
        if (pos == t) {
            cout << "YES\n";
            return 0;
        }
    }
    cout << "NO\n";
    return 0;
}