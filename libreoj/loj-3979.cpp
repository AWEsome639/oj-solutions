#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<pair<ll,ll>> mergeSeg(vector<pair<ll,ll>> segs) {
    sort(segs.begin(), segs.end());
    vector<pair<ll,ll>> out;
    for (auto &s : segs) {
        if (!out.empty() && s.first <= out.back().second + 1) {
            out.back().second = max(out.back().second, s.second);
        } else {
            out.push_back(s);
        }
    }
    return out;
}

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n): n(n), bit(n + 2, 0) {}
    void add(int i, int v) { for (++i; i <= n + 1; i += i & -i) bit[i] += v; }
    int sum(int i) { int s = 0; for (++i; i > 0; i -= i & -i) s += bit[i]; return s; }
    int range(int l, int r) { return sum(r) - (l > 0 ? sum(l - 1) : 0); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c, q;
    ll n, m;
    cin >> c >> n >> m >> q;
    map<ll, vector<pair<ll,ll>>> rowMap, colMap;
    vector<array<ll,4>> diags;
    for (int k = 0; k < q; ++k) {
        int t; ll x1,y1,x2,y2;
        cin >> t >> x1 >> y1 >> x2 >> y2;
        if (t == 1) rowMap[y1].push_back({x1, x2});
        else if (t == 2) colMap[x1].push_back({y1, y2});
        else diags.push_back({x1, y1, x2, y2});
    }

    vector<tuple<ll,ll,ll>> H, V;
    ll rowTotal = 0, colTotal = 0;
    for (auto &kv : rowMap) {
        auto segs = mergeSeg(kv.second);
        for (auto &s : segs) {
            H.push_back({kv.first, s.first, s.second});
            rowTotal += s.second - s.first + 1;
        }
    }
    for (auto &kv : colMap) {
        auto segs = mergeSeg(kv.second);
        for (auto &s : segs) {
            V.push_back({kv.first, s.first, s.second});
            colTotal += s.second - s.first + 1;
        }
    }

    // sweep intersections between H and V
    vector<ll> xs;
    for (auto &v : V) xs.push_back(get<0>(v));
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    auto xid = [&](ll x) { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); };

    struct Ev { ll y; int type; ll a, b; };
    vector<Ev> evs;
    for (auto &v : V) {
        ll x = get<0>(v), b = get<1>(v), t = get<2>(v);
        evs.push_back({b, 0, x, 1});
        evs.push_back({t + 1, 0, x, -1});
    }
    for (auto &h : H) evs.push_back({get<0>(h), 1, get<1>(h), get<2>(h)});
    sort(evs.begin(), evs.end(), [](const Ev &a, const Ev &b) {
        if (a.y != b.y) return a.y < b.y;
        return a.type < b.type;
    });

    Fenwick fw((int)xs.size());
    ll inter = 0;
    for (auto &e : evs) {
        if (e.type == 0) {
            fw.add(xid(e.a), (int)e.b);
        } else {
            int l = lower_bound(xs.begin(), xs.end(), e.a) - xs.begin();
            int r = upper_bound(xs.begin(), xs.end(), e.b) - xs.begin() - 1;
            if (l <= r) inter += fw.range(l, r);
        }
    }

    ll diagAdd = 0;
    for (auto &d : diags) {
        ll x1 = d[0], y1 = d[1], x2 = d[2], y2 = d[3];
        ll len = x2 - x1 + 1;
        unordered_set<ll> marked;
        marked.reserve(64);
        for (auto &h : H) {
            ll y = get<0>(h), l = get<1>(h), r = get<2>(h);
            if (y1 <= y && y <= y2) {
                ll i = y - y1, x = x1 + i;
                if (l <= x && x <= r) marked.insert(i);
            }
        }
        for (auto &v : V) {
            ll x = get<0>(v), b = get<1>(v), t = get<2>(v);
            if (x1 <= x && x <= x2) {
                ll i = x - x1, y = y1 + i;
                if (b <= y && y <= t) marked.insert(i);
            }
        }
        diagAdd += len - (ll)marked.size();
    }

    ll ans = rowTotal + colTotal - inter + diagAdd;
    cout << ans << '\n';
    return 0;
}
// Time: O(q log q), Memory: O(q)
