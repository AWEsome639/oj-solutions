#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (getline(cin, s)) {
        int n = (int)s.size();
        int i = 0;
        string out;
        while (i < n) {
            if (i + 1 < n && s[i + 1] == s[i]) {
                int cnt = 2;
                while (cnt < 9 && i + cnt < n && s[i + cnt] == s[i]) {
                    cnt++;
                }
                out.push_back((char)('0' + cnt));
                out.push_back(s[i]);
                i += cnt;
            } else {
                int j = i + 1;
                while (j < n && (j + 1 == n || s[j] != s[j + 1])) {
                    j++;
                }
                out.push_back('1');
                for (int k = i; k < j; k++) {
                    out.push_back(s[k]);
                    if (s[k] == '1') {
                        out.push_back('1');
                    }
                }
                out.push_back('1');
                i = j;
            }
        }
        cout << out << '\n';
    }
    return 0;
}
