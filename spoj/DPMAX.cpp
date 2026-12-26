#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

struct Pt { ll x, y; };
static bool operator<(const Pt& a, const Pt& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}
static bool operator==(const Pt& a, const Pt& b) { return a.x == b.x && a.y == b.y; }

static i128 cross(const Pt& o, const Pt& a, const Pt& b) {
    return (i128)(a.x - o.x) * (b.y - o.y) - (i128)(a.y - o.y) * (b.x - o.x);
}
static ll dot(const Pt& a, const Pt& b) { return a.x * b.x + a.y * b.y; }

static ll parseScaled(const string& s) {
    int i = 0, sign = 1;
    if (i < (int)s.size() && (s[i] == '-' || s[i] == '+')) {
        if (s[i] == '-') sign = -1;
        i++;
    }
    ll ip = 0;
    while (i < (int)s.size() && isdigit((unsigned char)s[i])) {
        ip = ip * 10 + (s[i] - '0');
        i++;
    }
    ll fp = 0;
    int fd = 0;
    if (i < (int)s.size() && s[i] == '.') {
        i++;
        while (i < (int)s.size() && isdigit((unsigned char)s[i])) {
            if (fd < 3) { fp = fp * 10 + (s[i] - '0'); fd++; }
            i++;
        }
    }
    while (fd < 3) { fp *= 10; fd++; }
    return sign * (ip * 1000 + fp);
}

static ll maxOnChain(const vector<Pt>& ch, const Pt& v) {
    int n = (int)ch.size();
    if (n == 0) return LLONG_MIN;
    if (n <= 5) {
        ll best = LLONG_MIN;
        for (int i = 0; i < n; i++) best = max(best, dot(ch[i], v));
        return best;
    }
    int l = 0, r = n - 1;
    while (r - l > 5) {
        int m1 = l + (r - l) / 3;
        int m2 = r - (r - l) / 3;
        ll f1 = dot(ch[m1], v), f2 = dot(ch[m2], v);
        if (f1 < f2) l = m1 + 1;
        else if (f1 > f2) r = m2 - 1;
        else { l = m1; r = m2; }
    }
    ll best = LLONG_MIN;
    for (int i = l; i <= r; i++) best = max(best, dot(ch[i], v));
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> pts(N);
    for (int i = 0; i < N; i++) {
        string sx, sy;
        cin >> sx >> sy;
        pts[i].x = parseScaled(sx);
        pts[i].y = parseScaled(sy);
    }
    vector<Pt> p = pts;
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    vector<Pt> lower, upper;
    for (int i = 0; i < (int)p.size(); i++) {
        while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p[i]) <= 0)
            lower.pop_back();
        lower.push_back(p[i]);
    }
    for (int i = (int)p.size() - 1; i >= 0; i--) {
        while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), p[i]) <= 0)
            upper.pop_back();
        upper.push_back(p[i]);
    }
    reverse(upper.begin(), upper.end());
    string out;
    out.reserve((size_t)N * 16);
    for (int i = 0; i < N; i++) {
        const Pt& v = pts[i];
        ll best = max(dot(lower[0], v), dot(lower.back(), v));
        best = max(best, max(dot(upper[0], v), dot(upper.back(), v)));
        if (v.y > 0) {
            best = max(best, maxOnChain(upper, v));
        } else if (v.y < 0) {
            best = max(best, maxOnChain(lower, v));
        }
        ll q = (best + 500) / 1000;
        char buf[64];
        snprintf(buf, sizeof(buf), "%lld.%03lld\n", q / 1000, q % 1000);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
