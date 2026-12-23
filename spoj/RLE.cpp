#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (getline(cin, s)) {
        if (!s.empty() && s.back() == '\r') s.pop_back();
        string out;
        out.reserve(s.size());
        int n = (int)s.size();
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && s[j] == s[i]) ++j;
            int len = j - i;
            if (len >= 4) {
                out += to_string(len);
                out.push_back('!');
                out.push_back(s[i]);
            } else {
                out.append(s, i, len);
            }
            i = j;
        }
        cout << out << '\n';
    }
    return 0;
}
