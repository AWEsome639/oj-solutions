#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (1LL << 62);
using MetricValues = array<ll, 3>;
using Best = array<pair<ll, int>, 3>;

static inline ll distanceToInterval(ll x, ll l, ll r) {
    if (x < l) return l - x;
    if (x > r) return x - r;
    return 0;
}

// A segment tree on compressed heights. Each leaf contains all currently
// active points having that height, ordered separately by three metrics.
struct SweepTree {
    int n = 0;
    vector<int> leafOf;
    vector<MetricValues> value;
    vector<array<set<pair<ll, int>>, 3>> leaves;
    vector<Best> tree;

    SweepTree() = default;
    SweepTree(const vector<int>& leafOf_, const vector<MetricValues>& value_,
              int coordinateCount)
        : n(coordinateCount), leafOf(leafOf_), value(value_),
          leaves(coordinateCount), tree(4 * coordinateCount) {
        build(1, 0, n - 1);
    }

    static Best emptyBest() {
        Best b;
        for (int c = 0; c < 3; ++c) b[c] = {INF, -1};
        return b;
    }

    void pull(int v) {
        for (int c = 0; c < 3; ++c)
            tree[v][c] = min(tree[v << 1][c], tree[v << 1 | 1][c]);
    }

    void build(int v, int l, int r) {
        if (l == r) {
            tree[v] = emptyBest();
            return;
        }
        int mid = (l + r) >> 1;
        build(v << 1, l, mid);
        build(v << 1 | 1, mid + 1, r);
        pull(v);
    }

    void refresh(int v, int l, int r, int idx) {
        if (l == r) {
            for (int c = 0; c < 3; ++c) {
                if (leaves[idx][c].empty()) tree[v][c] = {INF, -1};
                else tree[v][c] = *leaves[idx][c].begin();
            }
            return;
        }
        int mid = (l + r) >> 1;
        if (idx <= mid) refresh(v << 1, l, mid, idx);
        else refresh(v << 1 | 1, mid + 1, r, idx);
        pull(v);
    }

    void insert(int id) {
        int idx = leafOf[id];
        for (int c = 0; c < 3; ++c)
            leaves[idx][c].insert({value[id][c], id});
        refresh(1, 0, n - 1, idx);
    }

    void erase(int id) {
        int idx = leafOf[id];
        for (int c = 0; c < 3; ++c)
            leaves[idx][c].erase({value[id][c], id});
        refresh(1, 0, n - 1, idx);
    }

    Best query(int v, int l, int r, int ql, int qr) const {
        if (ql <= l && r <= qr) return tree[v];
        int mid = (l + r) >> 1;
        if (qr <= mid) return query(v << 1, l, mid, ql, qr);
        if (ql > mid) return query(v << 1 | 1, mid + 1, r, ql, qr);
        Best a = query(v << 1, l, mid, ql, qr);
        Best b = query(v << 1 | 1, mid + 1, r, ql, qr);
        for (int c = 0; c < 3; ++c) a[c] = min(a[c], b[c]);
        return a;
    }

    Best query(int ql, int qr) const {
        if (ql > qr) return emptyBest();
        return query(1, 0, n - 1, ql, qr);
    }
};

struct PointInfo {
    ll x, l, r, d;
    int pos;
};

struct QueryRange {
    int lessL, lessR;
    int middleL, middleR;
    int greaterL, greaterR;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<ll> h(n);
    for (ll& x : h) cin >> x;

    ll base = 0;
    for (int i = 0; i + 1 < n; ++i) base += llabs(h[i] - h[i + 1]);
    vector<ll> answer(n, base);

    // Exact O(1) evaluation, used for all adjacent swaps and all swaps
    // involving one of the two endpoints.
    auto evaluateExactSwap = [&](int i, int j) {
        if (i == j) return;
        int edges[4] = {i - 1, i, j - 1, j};
        sort(edges, edges + 4);
        ll oldCost = 0, newCost = 0;
        auto changedHeight = [&](int at) -> ll {
            if (at == i) return h[j];
            if (at == j) return h[i];
            return h[at];
        };
        for (int k = 0; k < 4; ++k) {
            int e = edges[k];
            if (e < 0 || e + 1 >= n || (k && e == edges[k - 1])) continue;
            oldCost += llabs(h[e] - h[e + 1]);
            newCost += llabs(changedHeight(e) - changedHeight(e + 1));
        }
        ll candidate = base + newCost - oldCost;
        answer[i] = min(answer[i], candidate);
        answer[j] = min(answer[j], candidate);
    };

    for (int i = 0; i + 1 < n; ++i) evaluateExactSwap(i, i + 1);
    for (int j = 1; j < n; ++j) evaluateExactSwap(0, j);
    for (int j = 0; j + 1 < n; ++j) evaluateExactSwap(n - 1, j);

    // Only pairs of internal, non-adjacent positions remain. For such a pair,
    // replacing h[i] and h[j] affects two disjoint pairs of edges. With
    // I[i]=[min(h[i-1],h[i+1]), max(h[i-1],h[i+1])] and
    // d[i]=dist(h[i],I[i]), the change is
    // 2*(dist(h[j],I[i])+dist(h[i],I[j])-d[i]-d[j]).
    int m = n - 2;
    if (m > 0) {
        vector<PointInfo> p(m);
        vector<ll> coordinates;
        coordinates.reserve(m);
        for (int id = 0; id < m; ++id) {
            int pos = id + 1;
            ll l = min(h[pos - 1], h[pos + 1]);
            ll r = max(h[pos - 1], h[pos + 1]);
            p[id] = {h[pos], l, r, distanceToInterval(h[pos], l, r), pos};
            coordinates.push_back(h[pos]);
        }
        sort(coordinates.begin(), coordinates.end());
        coordinates.erase(unique(coordinates.begin(), coordinates.end()),
                          coordinates.end());

        vector<int> leafOf(m);
        vector<QueryRange> qr(m);
        for (int id = 0; id < m; ++id) {
            leafOf[id] = lower_bound(coordinates.begin(), coordinates.end(), p[id].x)
                       - coordinates.begin();
            int a = lower_bound(coordinates.begin(), coordinates.end(), p[id].l)
                  - coordinates.begin();
            int b = upper_bound(coordinates.begin(), coordinates.end(), p[id].r)
                  - coordinates.begin();
            qr[id] = {0, a - 1, a, b - 1, b, (int)coordinates.size() - 1};
        }

        vector<int> queryOrder(m), byLeft(m), byRight(m);
        iota(queryOrder.begin(), queryOrder.end(), 0);
        iota(byLeft.begin(), byLeft.end(), 0);
        iota(byRight.begin(), byRight.end(), 0);

        vector<char> active(m, 0);
        vector<int> banned;

        auto evaluateInternal = [&](int i, int j) {
            if (j < 0) return;
            ll delta = 2 * (distanceToInterval(p[j].x, p[i].l, p[i].r)
                          + distanceToInterval(p[i].x, p[j].l, p[j].r)
                          - p[i].d - p[j].d);
            ll candidate = base + delta;
            answer[p[i].pos] = min(answer[p[i].pos], candidate);
            answer[p[j].pos] = min(answer[p[j].pos], candidate);
        };

        // Disable i-1, i, i+1. Thus every returned partner is both different
        // from i and non-adjacent to it. At most six updates are needed per i.
        auto runSweeps = [&](int kind) {
            fill(active.begin(), active.end(), 0);
            vector<MetricValues> values(m);
            for (int id = 0; id < m; ++id) {
                if (kind == 0) {
                    // Active when l[j] > x[i].
                    values[id] = {p[id].l - p[id].d,
                                  p[id].l - p[id].x - p[id].d,
                                  p[id].x + p[id].l - p[id].d};
                } else if (kind == 1) {
                    // Active when r[j] < x[i].
                    values[id] = {-p[id].r - p[id].d,
                                  -p[id].x - p[id].r - p[id].d,
                                  p[id].x - p[id].r - p[id].d};
                } else {
                    // Active when l[j] <= x[i] <= r[j].
                    values[id] = {-p[id].d,
                                  -p[id].x - p[id].d,
                                  p[id].x - p[id].d};
                }
            }
            SweepTree st(leafOf, values, (int)coordinates.size());

            auto activate = [&](int id) {
                st.insert(id);
                active[id] = 1;
            };
            auto deactivate = [&](int id) {
                st.erase(id);
                active[id] = 0;
            };
            auto banNeighborhood = [&](int id) {
                banned.clear();
                int pos = p[id].pos;
                for (int at = pos - 1; at <= pos + 1; ++at) {
                    if (at < 1 || at > n - 2) continue;
                    int other = at - 1;
                    if (active[other]) {
                        deactivate(other);
                        banned.push_back(other);
                    }
                }
            };
            auto restoreBanned = [&]() {
                for (int id : banned) activate(id);
                banned.clear();
            };
            auto queryThreeRegions = [&](int id) {
                Best a = st.query(qr[id].middleL, qr[id].middleR);
                Best b = st.query(qr[id].lessL, qr[id].lessR);
                Best c = st.query(qr[id].greaterL, qr[id].greaterR);
                evaluateInternal(id, a[0].second);
                evaluateInternal(id, b[1].second);
                evaluateInternal(id, c[2].second);
            };

            if (kind == 0) {
                sort(queryOrder.begin(), queryOrder.end(), [&](int a, int b) {
                    return p[a].x > p[b].x;
                });
                sort(byLeft.begin(), byLeft.end(), [&](int a, int b) {
                    return p[a].l > p[b].l;
                });
                int ptr = 0;
                for (int id : queryOrder) {
                    while (ptr < m && p[byLeft[ptr]].l > p[id].x)
                        activate(byLeft[ptr++]);
                    banNeighborhood(id);
                    queryThreeRegions(id);
                    restoreBanned();
                }
            } else if (kind == 1) {
                sort(queryOrder.begin(), queryOrder.end(), [&](int a, int b) {
                    return p[a].x < p[b].x;
                });
                sort(byRight.begin(), byRight.end(), [&](int a, int b) {
                    return p[a].r < p[b].r;
                });
                int ptr = 0;
                for (int id : queryOrder) {
                    while (ptr < m && p[byRight[ptr]].r < p[id].x)
                        activate(byRight[ptr++]);
                    banNeighborhood(id);
                    queryThreeRegions(id);
                    restoreBanned();
                }
            } else {
                sort(queryOrder.begin(), queryOrder.end(), [&](int a, int b) {
                    return p[a].x < p[b].x;
                });
                sort(byLeft.begin(), byLeft.end(), [&](int a, int b) {
                    return p[a].l < p[b].l;
                });
                priority_queue<pair<ll, int>, vector<pair<ll, int>>,
                               greater<pair<ll, int>>> expiration;
                int ptr = 0;
                for (int id : queryOrder) {
                    while (ptr < m && p[byLeft[ptr]].l <= p[id].x) {
                        int other = byLeft[ptr++];
                        activate(other);
                        expiration.push({p[other].r, other});
                    }
                    while (!expiration.empty() && expiration.top().first < p[id].x) {
                        int other = expiration.top().second;
                        expiration.pop();
                        deactivate(other);
                    }
                    banNeighborhood(id);
                    queryThreeRegions(id);
                    restoreBanned();
                }
            }
        };

        runSweeps(0);
        runSweeps(1);
        runSweeps(2);
    }

    for (ll x : answer) cout << x << '\n';
    return 0;
}
