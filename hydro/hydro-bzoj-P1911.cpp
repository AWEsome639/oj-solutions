#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
struct Line { i128 m, b; };
static i128 eval(const Line &l, i128 x) { return l.m * x + l.b; }
static void print128(i128 x) {
    if (x == 0) { cout << "0"; return; }
    if (x < 0) { cout << "-"; x = -x; }
    string s;
    while (x > 0) { s.push_back(char('0' + (int)(x % 10))); x /= 10; }
    reverse(s.begin(), s.end());
    cout << s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    ll a, b, c;
    cin >> a >> b >> c;
    vector<Line> hull;
    hull.reserve(n + 2);
    size_t head = 0;
    auto bad = [](const Line &A, const Line &B, const Line &C) -> bool {
        // slopes increasing A.m < B.m < C.m ; for max, B useless if xAB >= xBC
        return (A.b - B.b) * (C.m - B.m) >= (B.b - C.b) * (B.m - A.m);
    };
    auto addLine = [&](Line ln) {
        while (hull.size() > head && hull.back().m == ln.m) {
            if (hull.back().b >= ln.b) return;
            hull.pop_back();
        }
        while (hull.size() - head >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln))
            hull.pop_back();
        hull.push_back(ln);
    };
    auto query = [&](i128 x) -> i128 {
        while (head + 1 < hull.size() && eval(hull[head], x) <= eval(hull[head + 1], x)) head++;
        return eval(hull[head], x);
    };
    addLine({0, 0}); // j = 0, S = 0, dp = 0
    i128 S = 0;
    i128 dpi = 0;
    for (int i = 1; i <= n; i++) {
        ll x;
        if (!(cin >> x)) break;
        S += (i128)x;
        i128 best = query(S);
        dpi = (i128)a * S * S + (i128)b * S + (i128)c + best;
        if (i < n) {
            Line ln;
            ln.m = (i128)(-2LL * a) * S;
            ln.b = dpi + (i128)a * S * S - (i128)b * S;
            addLine(ln);
        }
    }
    print128(dpi);
    cout << "\n";
    return 0;
}
