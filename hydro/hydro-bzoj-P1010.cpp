#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
struct Line { long long m; i128 b; };
static i128 eval(const Line &l, long long x) {
    return (i128)l.m * (i128)x + l.b;
}
static bool bad(const Line &a, const Line &b, const Line &c) {
    // slopes strictly decreasing: a.m > b.m > c.m
    // intersection(a,b) >= intersection(b,c)
    return (b.b - a.b) * (i128)(b.m - c.m) >= (c.b - b.b) * (i128)(a.m - b.m);
}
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
    long long L;
    if (!(cin >> n >> L)) return 0;
    vector<Line> hull;
    hull.reserve(n + 2);
    size_t head = 0;
    auto addLine = [&](Line ln) {
        while (hull.size() - head >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln))
            hull.pop_back();
        hull.push_back(ln);
    };
    auto query = [&](long long x) -> i128 {
        while (head + 1 < hull.size() && eval(hull[head + 1], x) <= eval(hull[head], x)) head++;
        return eval(hull[head], x);
    };
    // j = 0 line: B[0] = S[0] + 0 + 1 = 1, dp[0] = 0
    addLine({-2, (i128)1});
    long long S = 0;
    i128 dpi = 0;
    for (int i = 1; i <= n; i++) {
        long long c;
        if (!(cin >> c)) break;
        S += c;
        long long A = S + i;
        long long X = A - L;
        i128 best = query(X);
        dpi = (i128)X * (i128)X + best;
        if (i < n) {
            long long B = S + i + 1;
            addLine({-2LL * B, dpi + (i128)B * (i128)B});
        }
    }
    print128(dpi);
    cout << "\n";
    return 0;
}
