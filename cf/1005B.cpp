#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();
    int i = n - 1, j = m - 1, cnt = 0;
    while (i >= 0 && j >= 0 && s[i] == t[j]) {
        ++cnt;
        --i; --j;
    }
    cout << (n + m - 2 * cnt) << '\n';
    return 0;
}