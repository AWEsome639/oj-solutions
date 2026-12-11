#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    while (T--) {
        int n;
        cin >> n;
        map<long long, int> cnt;
        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            cnt[x]++;
        }
        int mx = 0;
        for (map<long long, int>::iterator it = cnt.begin(); it != cnt.end(); ++it)
            if (it->second > mx) mx = it->second;
        bool allSame = true;
        for (map<long long, int>::iterator it = cnt.begin(); it != cnt.end(); ++it)
            if (it->second != mx) { allSame = false; break; }
        if (allSame) {
            out += "-1\n";
        } else {
            int m = 0;
            for (map<long long, int>::iterator it = cnt.begin(); it != cnt.end(); ++it)
                if (it->second == mx) m++;
            out += to_string(m);
            out += "\n";
            bool first = true;
            for (map<long long, int>::iterator it = cnt.begin(); it != cnt.end(); ++it) {
                if (it->second != mx) continue;
                if (!first) out += " ";
                first = false;
                out += to_string(it->first);
            }
            out += "\n";
        }
    }
    cout << out;
    return 0;
}
