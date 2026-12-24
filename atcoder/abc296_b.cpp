#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 0; i < 8; ++i) {
        string s;
        if (!(cin >> s)) return 0;
        for (int j = 0; j < 8; ++j) {
            if (s[j] == '*') {
                cout << char('a' + j) << char('1' + (7 - i)) << "\n";
                return 0;
            }
        }
    }
    return 0;
}
