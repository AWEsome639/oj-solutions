#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    if (s[0] == '4') {
        cout << "NO\n";
        return 0;
    }
    for (char c : s) {
        if (c != '1' && c != '4') {
            cout << "NO\n";
            return 0;
        }
    }
    for (int i = 0; i + 2 < (int)s.size(); ++i) {
        if (s[i] == '4' && s[i+1] == '4' && s[i+2] == '4') {
            cout << "NO\n";
            return 0;
        }
    }
    cout << "YES\n";
    return 0;
}