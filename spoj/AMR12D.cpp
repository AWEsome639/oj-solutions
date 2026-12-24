#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string s;
    while (T--) {
        cin >> s;
        int n = (int)s.size();
        set<string> subs;
        for (int i = 0; i < n; ++i) {
            string cur;
            for (int j = i; j < n; ++j) { cur.push_back(s[j]); subs.insert(cur); }
        }
        bool ok = true;
        for (const string &x : subs) {
            string r = x;
            reverse(r.begin(), r.end());
            if (!subs.count(r)) { ok = false; break; }
        }
        puts(ok ? "YES" : "NO");
    }
    return 0;
}
