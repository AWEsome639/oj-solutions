#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while(t--) {
        int n;
        string s;
        cin >> n >> s;
        string w;
        for(int i = 0; i < n; ++i) {
            w += s[i*2];
        }
        cout << w << '\n';
    }
    return 0;
}