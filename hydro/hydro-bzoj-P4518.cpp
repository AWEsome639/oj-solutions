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
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> S(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        S[i] = S[i - 1] + x;
    }
    const i128 INF = ((i128)1 << 120);
    vector<i128> prev(n + 1, INF), cur(n + 1, INF);
    prev[0] = 0;
    for (int day = 1; day <= m; day++) {
        fill(cur.begin(), cur.end(), INF);
        vector<Line> hull;
        hull.reserve(n + 2);
        size_t head = 0;
        auto bad = [](const Line &A, const Line &B, const Line &C) -> bool {
            // slopes strictly decreasing A.m > B.m > C.m, min query
            return (B.b - A.b) * (B.m - C.m) >= (C.b - B.b) * (A.m - B.m);
        };
        auto addLine = [&](Line ln) {
            while (hull.size() - head >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln))
                hull.pop_back();
            hull.push_back(ln);
        };
        auto query = [&](i128 x) -> i128 {
            while (head + 1 < hull.size() && eval(hull[head + 1], x) <= eval(hull[head], x)) head++;
            return eval(hull[head], x);
        };
        for (int i = day; i <= n; i++) {
            int k = i - 1;
            if (prev[k] < INF / 2) {
                Line ln;
                ln.m = (i128)(-2) * S[k];
                ln.b = prev[k] + (i128)S[k] * S[k];
                addLine(ln);
            }
            if (!hull.empty()) {
                i128 best = query((i128)S[i]);
                cur[i] = (i128)S[i] * S[i] + best;
            }
        }
        prev.swap(cur);
    }
    i128 ans = (i128)m * prev[n] - (i128)S[n] * S[n];
    print128(ans);
    cout << "\n";
    return 0;
}
