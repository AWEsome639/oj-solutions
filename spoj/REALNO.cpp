#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static i128 pow10i(int e) { i128 r = 1; while (e--) r *= 10; return r; }
static bool parseDecimal(const string &s, string &intPart, string &fracPart) {
    size_t pos = s.find('.');
    if (pos == string::npos) { intPart = s; fracPart = ""; return true; }
    intPart = s.substr(0, pos);
    fracPart = s.substr(pos + 1);
    for (char c : fracPart) if (c < '0' || c > '9') return false;
    for (char c : intPart) if (c < '0' || c > '9') return false;
    if (intPart.empty()) intPart = "0";
    return true;
}
static i128 to128(const string &s) {
    i128 x = 0;
    for (char c : s) x = x * 10 + (c - '0');
    return x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<string> ip(n), fp(n);
        vector<int> dec(n);
        int maxDec = 0;
        bool scientific = false;
        for (int i = 0; i < n; ++i) {
            string s;
            cin >> s;
            if (s.find('e') != string::npos || s.find('E') != string::npos) scientific = true;
            if (!parseDecimal(s, ip[i], fp[i])) scientific = true;
            dec[i] = (int)fp[i].size();
            maxDec = max(maxDec, dec[i]);
        }
        bool found = false;
        if (!scientific && maxDec <= 30) {
            vector<i128> a(n);
            for (int i = 0; i < n; ++i) {
                i128 base = to128(ip[i] + fp[i]);
                a[i] = base * pow10i(maxDec - dec[i]);
            }
            sort(a.begin(), a.end());
            i128 S = pow10i(maxDec);
            for (int j = 1; j < n && !found; ++j) {
                i128 low = S - a[j];
                i128 high = 2 * S - a[j];
                auto it = upper_bound(a.begin(), a.begin() + j, low);
                if (it != a.begin() + j && *it < high) found = true;
            }
        } else {
            vector<long double> a(n);
            for (int i = 0; i < n; ++i) {
                string s = ip[i] + (fp[i].empty() ? "" : "." + fp[i]);
                a[i] = stold(s);
            }
            sort(a.begin(), a.end());
            for (int j = 1; j < n && !found; ++j) {
                long double low = 1.0L - a[j];
                long double high = 2.0L - a[j];
                auto it = upper_bound(a.begin(), a.begin() + j, low);
                if (it != a.begin() + j && *it < high) found = true;
            }
        }
        cout << (found ? "found\n" : "not found\n");
    }
    return 0;
}
