#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        int m, n;
        cin >> s >> m >> n;
        long long len = (long long)s.size();
        long long ops = 0;
        for (int i = 0; i < (int)s.size(); ) {
            if (s[i] != 'a') { ++i; continue; }
            int j = i;
            while (j < (int)s.size() && s[j] == 'a') ++j;
            ops += (j - i) / m;
            i = j;
        }
        long long delta = (long long)n - m;
        long long minlen, maxlen;
        if (delta >= 0) {
            minlen = len;
            maxlen = len + ops * delta;
        } else {
            maxlen = len;
            minlen = len + ops * delta;
        }
        cout << minlen << ' ' << maxlen << '\n';
    }
    return 0;
}
