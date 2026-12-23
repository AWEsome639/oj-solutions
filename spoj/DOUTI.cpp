#include <bits/stdc++.h>
using namespace std;

long long jdnGreg(long long d, long long m, long long y) {
    long long a = (14 - m) / 12;
    long long yy = y + 4800 - a;
    long long mm = m + 12 * a - 3;
    return d + (153 * mm + 2) / 5 + 365 * yy + yy / 4 - yy / 100 + yy / 400 - 32045;
}
long long jdnJul(long long d, long long m, long long y) {
    long long a = (14 - m) / 12;
    long long yy = y + 4800 - a;
    long long mm = m + 12 * a - 3;
    return d + (153 * mm + 2) / 5 + 365 * yy + yy / 4 - 32083;
}
void fromGreg(long long J, long long &d, long long &m, long long &y) {
    long long l = J + 68569;
    long long n = 4 * l / 146097;
    l = l - (146097 * n + 3) / 4;
    long long i = 4000 * (l + 1) / 1461001;
    l = l - 1461 * i / 4 + 31;
    long long j = 80 * l / 2447;
    d = l - 2447 * j / 80;
    l = j / 11;
    m = j + 2 - 12 * l;
    y = 100 * (n - 49) + i + l;
}
void fromJul(long long J, long long &d, long long &m, long long &y) {
    long long c = J + 32082;
    long long dd = (4 * c + 3) / 1461;
    long long e = c - 1461 * dd / 4;
    long long mm = (5 * e + 2) / 153;
    d = e - (153 * mm + 2) / 5 + 1;
    m = mm + 3 - 12 * (mm / 10);
    y = dd - 4800 + mm / 10;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const string wdNames[7] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
    const string monNames[13] = {"","January","February","March","April","May","June","July","August","September","October","November","December"};
    map<string,int> wdId, monId;
    for (int i = 0; i < 7; ++i) wdId[wdNames[i]] = i;
    for (int i = 1; i <= 12; ++i) monId[monNames[i]] = i;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "#") break;
        if (line.empty()) continue;
        istringstream iss(line);
        string wd, mon;
        long long d, y;
        iss >> wd >> d >> mon >> y;
        int wantWd = wdId[wd];
        int m = monId[mon];
        long long jg = jdnGreg(d, m, y);
        long long jj = jdnJul(d, m, y);
        int wg = (int)((jg % 7 + 7) % 7);
        int wj = (int)((jj % 7 + 7) % 7);
        long long od, om, oy;
        bool oldStyle;
        if (wg == wantWd && wj != wantWd) {
            // input is new style (Gregorian), convert to old style (Julian)
            fromJul(jg, od, om, oy);
            oldStyle = true;
        } else {
            // input is old style (Julian), convert to new style (Gregorian)
            fromGreg(jj, od, om, oy);
            oldStyle = false;
        }
        cout << wd << ' ' << od;
        if (oldStyle) cout << '*';
        cout << ' ' << monNames[om] << ' ' << oy << '\n';
    }
    return 0;
}
