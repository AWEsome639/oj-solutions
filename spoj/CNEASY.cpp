#include <bits/stdc++.h>
using namespace std;
static int parseHundredths(const string &s) {
    size_t pos = s.find('.');
    int whole = 0;
    if (pos == string::npos) {
        whole = atoi(s.c_str());
        return whole * 100;
    }
    string a = s.substr(0, pos);
    whole = a.empty() ? 0 : atoi(a.c_str());
    string frac = s.substr(pos + 1);
    while (frac.size() < 2) frac.push_back('0');
    if (frac.size() > 2) frac = frac.substr(0, 2);
    return whole * 100 + atoi(frac.c_str());
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    while (T--) {
        int n;
        cin >> n;
        vector<int> ang(n);
        for (int i = 0; i < n; ++i) {
            string name, d;
            cin >> name >> d;
            ang[i] = parseHundredths(d);
        }
        sort(ang.begin(), ang.end());
        ang.erase(unique(ang.begin(), ang.end()), ang.end());
        int m = ang.size();
        int maxGap = 0;
        for (int i = 0; i + 1 < m; ++i) maxGap = max(maxGap, ang[i + 1] - ang[i]);
        int wrap = ang[0] + 36000 - ang[m - 1];
        maxGap = max(maxGap, wrap);
        int arc = 36000 - maxGap; // hundredths of degree
        long long seconds = ((long long)arc * 3 + 24) / 25; // ceil(arc/100 * 12)
        out += to_string(seconds);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
