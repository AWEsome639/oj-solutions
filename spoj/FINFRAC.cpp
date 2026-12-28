#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
static string tostr(i128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) { s.push_back(char('0' + x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    long long a0, b0, c0, d0;
    while (cin >> a0 >> b0 >> c0 >> d0) {
        i128 a = a0, b = b0, c = c0, d = d0;
        i128 ln = 0, ld = 1, rn = 1, rd = 0; // left=0/1, right=1/0
        i128 p = 0, q = 1;
        for (;;) {
            i128 mn = ln + rn, md = ld + rd;
            if (mn * b <= a * md) {
                i128 num = a * ld - b * ln;
                i128 den = b * rn - a * rd;
                i128 k = num / den;
                if (k < 1) k = 1;
                ln += k * rn;
                ld += k * rd;
            } else if (mn * d >= c * md) {
                i128 num = d * rn - c * rd;
                i128 den = c * ld - d * ln;
                i128 k = num / den;
                if (k < 1) k = 1;
                rn += k * ln;
                rd += k * ld;
            } else {
                p = mn; q = md;
                break;
            }
        }
        cout << tostr(p) << '/' << tostr(q) << '\n';
    }
    return 0;
}
