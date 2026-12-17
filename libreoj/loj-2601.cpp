#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 100005;

int n, m;
ll k;
int d[MAXN];
ll latest[MAXN], down_[MAXN], pref[MAXN];
ll arrive[MAXN], depart_[MAXN];
int from_[MAXN], to_[MAXN];
ll start_[MAXN];

struct SegTree {
    int n;
    ll mn[MAXN * 4], lz[MAXN * 4];
    void build(int p, int l, int r, const ll *arr) {
        lz[p] = 0;
        if (l == r) { mn[p] = arr[l]; return; }
        int mid = (l + r) >> 1;
        build(p << 1, l, mid, arr);
        build(p << 1 | 1, mid + 1, r, arr);
        mn[p] = min(mn[p << 1], mn[p << 1 | 1]);
    }
    void apply(int p, ll v) { mn[p] += v; lz[p] += v; }
    void push(int p) {
        if (lz[p] != 0) {
            apply(p << 1, lz[p]);
            apply(p << 1 | 1, lz[p]);
            lz[p] = 0;
        }
    }
    void rangeAdd(int p, int l, int r, int ql, int qr, ll v) {
        if (ql <= l && r <= qr) { apply(p, v); return; }
        push(p);
        int mid = (l + r) >> 1;
        if (ql <= mid) rangeAdd(p << 1, l, mid, ql, qr, v);
        if (qr > mid) rangeAdd(p << 1 | 1, mid + 1, r, ql, qr, v);
        mn[p] = min(mn[p << 1], mn[p << 1 | 1]);
    }
    ll queryMin(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mn[p];
        push(p);
        int mid = (l + r) >> 1;
        ll res = (ll)4e18;
        if (ql <= mid) res = min(res, queryMin(p << 1, l, mid, ql, qr));
        if (qr > mid) res = min(res, queryMin(p << 1 | 1, mid + 1, r, ql, qr));
        return res;
    }
    int firstLE(int p, int l, int r, int ql, int qr, ll v) {
        if (qr < l || r < ql || mn[p] > v) return -1;
        if (l == r) return l;
        push(p);
        int mid = (l + r) >> 1;
        int res = firstLE(p << 1, l, mid, ql, qr, v);
        if (res != -1) return res;
        return firstLE(p << 1 | 1, mid + 1, r, ql, qr, v);
    }
} seg;

set<int> barriers;      // stations t in [2, n-1] with slack <= 0
set<int> active;        // edges i in [1, n-1] with d[i] > 0
// max-heap of (gain, -edge)
priority_queue<pair<ll, int> > heap;

void pushBlockAt(int startEdge, int r) {
    if (startEdge > r - 1) return;
    set<int>::iterator it = active.lower_bound(startEdge);
    if (it == active.end() || *it > r - 1) return;
    int j = *it;
    heap.push(make_pair(pref[r] - pref[j], -j));
}

int nextBarrier(int i) {
    set<int>::iterator it = barriers.upper_bound(i);
    return it == barriers.end() ? n : *it;
}

int blockStartOf(int i) {
    set<int>::iterator it = barriers.upper_bound(i);
    if (it == barriers.begin()) return 1;
    --it;
    return *it;
}

int main() {
    if (scanf("%d %d %lld", &n, &m, &k) != 3) return 0;
    for (int i = 1; i < n; i++) scanf("%d", &d[i]);
    for (int i = 1; i <= m; i++) {
        scanf("%lld %d %d", &start_[i], &from_[i], &to_[i]);
        if (start_[i] > latest[from_[i]]) latest[from_[i]] = start_[i];
        down_[to_[i]]++;
    }
    for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + down_[i];

    if (n >= 2) {
        arrive[1] = 0;
        for (int i = 1; i <= n; i++) {
            depart_[i] = max(arrive[i], latest[i]);
            if (i < n) arrive[i + 1] = depart_[i] + d[i];
        }
        ll slack[MAXN];
        for (int i = 1; i <= n; i++) slack[i] = 0;
        for (int i = 2; i <= n; i++) slack[i] = arrive[i] - latest[i];
        seg.n = n;
        seg.build(1, 1, n, slack);
        for (int i = 2; i <= n - 1; i++) if (slack[i] <= 0) barriers.insert(i);
        for (int i = 1; i < n; i++) if (d[i] > 0) active.insert(i);

        // initial blocks
        int prev = 1;
        for (set<int>::iterator it = barriers.begin(); it != barriers.end(); ++it) {
            int r = *it;
            pushBlockAt(prev, r);
            prev = r;
        }
        pushBlockAt(prev, n);

        while (k > 0 && !heap.empty()) {
            pair<ll, int> top = heap.top(); heap.pop();
            ll g = top.first;
            int i = -top.second;
            if (active.find(i) == active.end()) continue;
            int prevStart = blockStartOf(i);
            int r = nextBarrier(i);
            set<int>::iterator it = active.lower_bound(prevStart);
            if (it == active.end() || *it != i) continue; // not the block candidate
            ll gainNow = pref[r] - pref[i];
            if (g != gainNow) {
                heap.push(make_pair(gainNow, -i));
                continue;
            }
            if (gainNow <= 0) break;
            ll c = min(k, (ll)d[i]);
            int L = i + 1, R = r - 1;
            if (L <= R) {
                ll ms = seg.queryMin(1, 1, n, L, R);
                if (ms < c) c = ms;
            }
            if (c <= 0) continue;
            k -= c;
            d[i] -= (int)c;
            seg.rangeAdd(1, 1, n, i + 1, r, -c);

            vector<int> newB;
            if (L <= R) {
                int pos = L;
                while (pos <= R) {
                    int t = seg.firstLE(1, 1, n, pos, R, 0);
                    if (t == -1) break;
                    newB.push_back(t);
                    barriers.insert(t);
                    pos = t + 1;
                }
            }
            // push candidates for blocks that start at each newly created barrier
            for (size_t z = 0; z < newB.size(); ++z) {
                int t = newB[z];
                pushBlockAt(t, nextBarrier(t));
            }
            if (d[i] == 0) {
                active.erase(i);
                int rNow = nextBarrier(i);
                int st = blockStartOf(i);
                pushBlockAt(st, rNow);
            } else {
                int rNow = nextBarrier(i);
                heap.push(make_pair(pref[rNow] - pref[i], -i));
            }
        }
    }

    // final rebuild
    arrive[1] = 0;
    for (int i = 1; i <= n; i++) {
        depart_[i] = max(arrive[i], latest[i]);
        if (i < n) arrive[i + 1] = depart_[i] + d[i];
    }
    ll ans = 0;
    for (int i = 1; i <= m; i++) ans += arrive[to_[i]] - start_[i];
    printf("%lld\n", ans);
    return 0;
}
