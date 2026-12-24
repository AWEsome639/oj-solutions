#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
struct Pt { ll x, y; };
static inline i128 cross(const Pt &a, const Pt &b) { return (i128)a.x * b.y - (i128)a.y * b.x; }
static string i128str(i128 v) {
    if (v == 0) return "0";
    bool neg = v < 0; if (neg) v = -v;
    string s;
    while (v > 0) { s.push_back((char)('0' + (int)(v % 10))); v /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<Pt> p(N);
    for (int i = 0; i < N; ++i) scanf("%lld %lld", &p[i].x, &p[i].y);
    vector<i128> pref(N, 0);
    for (int i = 0; i + 1 < N; ++i) pref[i + 1] = pref[i] + cross(p[i], p[i + 1]);
    i128 total = pref[N - 1] + cross(p[N - 1], p[0]);
    if (total < 0) total = -total;
    string out;
    out.reserve((size_t)Q * 24);
    while (Q--) {
        int a, b;
        scanf("%d %d", &a, &b);
        i128 s = pref[b] - pref[a] + cross(p[b], p[a]);
        if (s < 0) s = -s;
        i128 other = total - s;
        i128 small = s < other ? s : other;
        i128 whole = small / 2;
        int rem = (int)(small % 2);
        out += i128str(whole);
        out += (rem ? ".5\n" : ".0\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
