#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    cin.ignore();
    while (t--) {
        string s;
        getline(cin, s);
        int n = s.size() / 2;
        for (int i = 0; i < n; i += 2)
            cout << s[i];
        cout << '\n';
    }
    return 0;
}