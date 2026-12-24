#include <bits/stdc++.h>
using namespace std;
array<int, 26> parseSub(const string &t) {
    array<int, 26> res{};
    for (int i = 0; i < (int)t.size(); i++) {
        int e = t[i] - 'A';
        int v = 1;
        if (i + 1 < (int)t.size() && t[i + 1] >= '0' && t[i + 1] <= '9') {
            v = t[i + 1] - '0';
            i++;
        }
        res[e] = v;
    }
    return res;
}
array<long long, 26> sumSide(const string &side) {
    array<long long, 26> sum{};
    int start = 0;
    while (start <= (int)side.size()) {
        int pos = (int)side.find('+', start);
        string t = side.substr(start, pos == (int)string::npos ? string::npos : pos - start);
        if (!t.empty() && t != "?") {
            auto v = parseSub(t);
            for (int e = 0; e < 26; e++) sum[e] += v[e];
        }
        if (pos == (int)string::npos) break;
        start = pos + 1;
    }
    return sum;
}
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    string s;
    while (n--) {
        cin >> s;
        int eq = (int)s.find('=');
        string L = s.substr(0, eq), R = s.substr(eq + 1);
        bool qLeft = L.find('?') != string::npos;
        auto a = sumSide(L), b = sumSide(R);
        bool ok = true, any = false;
        int x[26];
        for (int e = 0; e < 26; e++) {
            long long v = qLeft ? (b[e] - a[e]) : (a[e] - b[e]);
            if (v < 0 || v > 9) { ok = false; break; }
            x[e] = (int)v;
            if (x[e] > 0) any = true;
        }
        if (!ok || !any) { puts("No Solution"); continue; }
        string ans;
        for (int e = 0; e < 26; e++) {
            if (x[e] > 0) {
                ans.push_back(char('A' + e));
                if (x[e] > 1) ans.push_back(char('0' + x[e]));
            }
        }
        puts(ans.c_str());
    }
    return 0;
}
