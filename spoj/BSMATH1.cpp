#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static int digitVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    return -1;
}
static bool validDigits(const string &s, int base) {
    for (char c : s) { int d = digitVal(c); if (d < 0 || d >= base) return false; }
    return true;
}
static i128 parseBase(const string &s, int base) {
    i128 v = 0;
    for (char c : s) v = v * base + digitVal(c);
    return v;
}
static string formatBase(i128 v, int base) {
    if (v == 0) return "0";
    bool neg = v < 0;
    if (neg) v = -v;
    string s;
    const char *digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    while (v > 0) { s.push_back(digits[(int)(v % base)]); v /= base; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}
struct Query { string x, op, y; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        string A, op1, B, eq, C;
        cin >> A >> op1 >> B >> eq >> C;
        int I;
        cin >> I;
        vector<Query> qs(I);
        for (int i = 0; i < I; ++i) cin >> qs[i].x >> qs[i].op >> qs[i].y >> eq;
        int baseFound = -1;
        for (int b = 2; b <= 36; ++b) {
            bool ok = validDigits(A, b) && validDigits(B, b) && validDigits(C, b);
            for (int i = 0; i < I && ok; ++i)
                if (!validDigits(qs[i].x, b) || !validDigits(qs[i].y, b)) ok = false;
            if (!ok) continue;
            i128 va = parseBase(A, b), vb = parseBase(B, b), vc = parseBase(C, b);
            bool good = false;
            if (op1 == "-") good = (va - vb == vc);
            else if (op1 == "+") good = (va + vb == vc);
            if (good) { baseFound = b; break; }
        }
        cout << "SECTION " << tc << " (BASE " << baseFound << ")\n";
        for (auto &q : qs) {
            i128 vx = parseBase(q.x, baseFound), vy = parseBase(q.y, baseFound);
            i128 res = (q.op == "+") ? (vx + vy) : (vx - vy);
            cout << "  " << q.x << " " << q.op << " " << q.y << " = " << formatBase(res, baseFound) << "\n";
        }
    }
    return 0;
}
