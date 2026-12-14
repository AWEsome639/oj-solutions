#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<ll, ll> pll;

int N;
vector<pll> vec[1600005];
vector<pll> up[1600005], down[1600005];
bool built[1600005];

ll cross(const pll &a, const pll &b, const pll &c) {
    return (b.first - a.first) * (c.second - a.second)
         - (b.second - a.second) * (c.first - a.first);
}

void buildHull(int o) {
    sort(vec[o].begin(), vec[o].end());
    vec[o].erase(unique(vec[o].begin(), vec[o].end()), vec[o].end());
    int sz = vec[o].size();
    up[o].clear(); down[o].clear();
    for (int i = 0; i < sz; ++i) {
        while (up[o].size() >= 2 && cross(up[o][up[o].size() - 2], up[o].back(), vec[o][i]) >= 0)
            up[o].pop_back();
        up[o].push_back(vec[o][i]);
    }
    for (int i = 0; i < sz; ++i) {
        while (down[o].size() >= 2 && cross(down[o][down[o].size() - 2], down[o].back(), vec[o][i]) <= 0)
            down[o].pop_back();
        down[o].push_back(vec[o][i]);
    }
    built[o] = true;
}

void insert(int o, int l, int r, int pos, ll x, ll y) {
    vec[o].push_back({x, y});
    if (l == r) { buildHull(o); return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) insert(o << 1, l, mid, pos, x, y);
    else insert(o << 1 | 1, mid + 1, r, pos, x, y);
    if (r == pos) buildHull(o);
}

ll dot(const pll &p, ll a, ll b) { return a * p.first + b * p.second; }

ll searchHull(const vector<pll> &h, ll a, ll b) {
    int lo = 0, hi = (int)h.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (dot(h[mid], a, b) < dot(h[mid + 1], a, b)) lo = mid + 1;
        else hi = mid;
    }
    return dot(h[lo], a, b);
}

ll query(int o, int l, int r, int ql, int qr, ll a, ll b) {
    if (ql <= l && r <= qr) {
        if (!built[o]) return LLONG_MIN;
        if (b >= 0) return searchHull(up[o], a, b);
        return searchHull(down[o], a, b);
    }
    int mid = (l + r) >> 1;
    ll ans = LLONG_MIN;
    if (ql <= mid) ans = max(ans, query(o << 1, l, mid, ql, qr, a, b));
    if (qr > mid) ans = max(ans, query(o << 1 | 1, mid + 1, r, ql, qr, a, b));
    return ans;
}

int main() {
    scanf("%d", &N);
    char type[4];
    scanf("%s", type);
    ll last = 0;
    int cnt = 0;
    for (int op = 0; op < N; ++op) {
        char cmd[4];
        scanf("%s", cmd);
        if (cmd[0] == 'A') {
            ll x, y;
            scanf("%lld %lld", &x, &y);
            if (type[0] != 'E') {
                x ^= (last & 0x7fffffff);
                y ^= (last & 0x7fffffff);
            }
            ++cnt;
            insert(1, 1, N, cnt, x, y);
        } else {
            ll x, y, l, r;
            scanf("%lld %lld %lld %lld", &x, &y, &l, &r);
            if (type[0] != 'E') {
                ll mask = last & 0x7fffffff;
                x ^= mask; y ^= mask; l ^= mask; r ^= mask;
            }
            ll ans = query(1, 1, N, (int)l, (int)r, x, y);
            printf("%lld\n", ans);
            last = ans;
        }
    }
    return 0;
}
// Time: O(N log^2 N), Memory: O(N log N)
