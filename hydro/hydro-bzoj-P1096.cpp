#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
struct Line { ll m; i128 b; };
static i128 eval(const Line &l, ll x) { return (i128)l.m * x + l.b; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> X(N + 1), P(N + 1), C(N + 1);
    for (int i = 1; i <= N; i++) cin >> X[i] >> P[i] >> C[i];
    int lastPos = 0;
    for (int i = 1; i <= N; i++) if (P[i] > 0) lastPos = i;
    if (lastPos == 0) { cout << 0 << "\n"; return 0; }
    vector<ll> S(N + 1, 0), W(N + 1, 0), dp(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        S[i] = S[i - 1] + P[i];
        W[i] = W[i - 1] + P[i] * X[i];
    }
    vector<Line> hull;
    hull.reserve(N + 2);
    size_t head = 0;
    auto bad = [](const Line &a, const Line &b, const Line &c) -> bool {
        // slopes a.m > b.m > c.m
        return (b.b - a.b) * (i128)(b.m - c.m) >= (c.b - b.b) * (i128)(a.m - b.m);
    };
    auto addLine = [&](Line ln) {
        while (hull.size() > head && hull.back().m == ln.m) {
            if (hull.back().b <= ln.b) return;
            hull.pop_back();
        }
        while (hull.size() - head >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln))
            hull.pop_back();
        hull.push_back(ln);
    };
    auto query = [&](ll x) -> i128 {
        while (head + 1 < hull.size() && eval(hull[head + 1], x) <= eval(hull[head], x)) head++;
        return eval(hull[head], x);
    };
    addLine({0, 0}); // j = 0
    for (int i = 1; i <= N; i++) {
        i128 base = (i128)C[i] + (i128)X[i] * S[i - 1] - (i128)W[i - 1];
        i128 best = query(X[i]);
        dp[i] = (ll)(base + best);
        Line ln;
        ln.m = -S[i];
        ln.b = (i128)dp[i] + W[i];
        if (i < N) addLine(ln);
    }
    cout << dp[lastPos] << "\n";
    return 0;
}
