#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        string s; cin >> s;
        string t = s;
        sort(t.begin(), t.end());
        if (t == s) {
            // sorted string is s, try next_permutation
            if (next_permutation(t.begin(), t.end())) {
                cout << "YES\n" << t << "\n";
            } else {
                cout << "NO\n";
            }
        } else {
            cout << "YES\n" << t << "\n";
        }
    }
}