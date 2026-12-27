#include <bits/stdc++.h>
using namespace std;

// Look-and-say next element generator
int main() {
    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        string res;
        int n = s.size();
        for (int i = 0; i < n;) {
            char c = s[i];
            int cnt = 1;
            while (i + cnt < n && s[i + cnt] == c) ++cnt;
            res += to_string(cnt);
            res += c;
            i += cnt;
        }
        cout << res << '\n';
    }
    return 0;
}
