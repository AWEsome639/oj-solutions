#include <bits/stdc++.h>
using namespace std;

// remove leading zeros but keep at least one digit
string strip(string s) {
    size_t p = s.find_first_not_of('0');
    if (p == string::npos) return "0";
    return s.substr(p);
}

// compare magnitudes of two stripped numeric strings: -1, 0, 1
int cmpMag(const string &x, const string &y) {
    if (x.size() != y.size()) return x.size() < y.size() ? -1 : 1;
    if (x == y) return 0;
    return x < y ? -1 : 1;
}

// compute x - y, requires x >= y, both already stripped
string subMag(const string &x, const string &y) {
    string r;
    int i = (int)x.size() - 1;
    int j = (int)y.size() - 1;
    int borrow = 0;
    while (i >= 0) {
        int d = (x[i] - '0') - borrow - (j >= 0 ? (y[j] - '0') : 0);
        if (d < 0) {
            d += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        r.push_back((char)('0' + d));
        --i;
        --j;
    }
    // drop trailing zeros produced at the high end (they are at the back now)
    while (r.size() > 1 && r.back() == '0') r.pop_back();
    reverse(r.begin(), r.end());
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    if (!(cin >> a)) return 0;
    cin >> b;

    a = strip(a);
    b = strip(b);

    int c = cmpMag(a, b);
    string res;
    if (c == 0) {
        res = "0";
    } else if (c > 0) {
        res = subMag(a, b);
    } else {
        res = "-" + subMag(b, a);
    }

    cout << res << '\n';
    return 0;
}
