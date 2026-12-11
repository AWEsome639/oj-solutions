#include <cstdio>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

static int n;
static vector<vector<int> > g;
static vector<int> par, tin, tout, sub, euler;
static int S;
static vector<vector<int> > seg;

static void buildSeg() {
    S = 1;
    while (S < n) S <<= 1;
    seg.assign(2 * S, vector<int>());
    for (int i = 0; i < n; ++i) seg[S + i].push_back(sub[euler[i]]);
    for (int i = S - 1; i >= 1; --i) {
        const vector<int> &a = seg[2 * i], &b = seg[2 * i + 1];
        seg[i].resize(a.size() + b.size());
        merge(a.begin(), a.end(), b.begin(), b.end(), seg[i].begin());
    }
}

static long long bestDiff;

static void consider(int x, int y, int z) {
    if (x <= 0 || y <= 0 || z <= 0) return;
    int mx = max(x, max(y, z));
    int mn = min(x, min(y, z));
    if ((long long)mx - mn < bestDiff) bestDiff = (long long)mx - mn;
}

static int queryClosest(int l, int r, int x) {
    if (l > r) return -1;
    l += S; r += S;
    int bestVal = -1, bestD = 1 << 30;
    while (l <= r) {
        if (l & 1) {
            const vector<int> &v = seg[l];
            if (!v.empty()) {
                vector<int>::const_iterator it = lower_bound(v.begin(), v.end(), x);
                if (it != v.end() && *it - x < bestD) { bestD = *it - x; bestVal = *it; }
                if (it != v.begin()) { --it; if (x - *it < bestD) { bestD = x - *it; bestVal = *it; } }
            }
            ++l;
        }
        if (!(r & 1)) {
            const vector<int> &v = seg[r];
            if (!v.empty()) {
                vector<int>::const_iterator it = lower_bound(v.begin(), v.end(), x);
                if (it != v.end() && *it - x < bestD) { bestD = *it - x; bestVal = *it; }
                if (it != v.begin()) { --it; if (x - *it < bestD) { bestD = x - *it; bestVal = *it; } }
            }
            --r;
        }
        l >>= 1; r >>= 1;
    }
    return bestVal;
}

static int closestInSet(const multiset<int> &ms, int x) {
    if (ms.empty()) return -1;
    multiset<int>::const_iterator it = ms.lower_bound(x);
    int bestVal = -1, bestD = 1 << 30;
    if (it != ms.end()) { bestD = *it - x; bestVal = *it; }
    if (it != ms.begin()) { --it; if (x - *it < bestD) { bestD = x - *it; bestVal = *it; } }
    return bestVal;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    g.assign(n + 1, vector<int>());
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    par.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    sub.assign(n + 1, 0);
    euler.assign(n, 0);
    vector<int> st;
    st.push_back(1);
    par[1] = 0;
    int timer = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        tin[u] = timer;
        euler[timer] = u;
        ++timer;
        for (int i = 0; i < (int)g[u].size(); ++i) {
            int v = g[u][i];
            if (v == par[u]) continue;
            par[v] = u;
            st.push_back(v);
        }
    }
    for (int i = 1; i <= n; ++i) sub[i] = 1;
    for (int i = n - 1; i >= 0; --i) {
        int u = euler[i];
        if (par[u]) sub[par[u]] += sub[u];
    }
    for (int u = 1; u <= n; ++u) tout[u] = tin[u] + sub[u] - 1;
    buildSeg();
    bestDiff = (long long)n;
    // case a: descendant second cut
    for (int u = 2; u <= n; ++u) {
        int s = sub[u];
        if (s <= 1) continue;
        int target = s / 2;
        int x = queryClosest(tin[u] + 1, tout[u], target);
        if (x > 0) consider(x, s - x, n - s);
    }
    // case b sweep: earlier disjoint nodes
    {
        vector<int> byTout(n);
        for (int i = 0; i < n; ++i) byTout[i] = i + 1;
        sort(byTout.begin(), byTout.end(), [](int a, int b) { return tout[a] < tout[b]; });
        vector<int> byTin(n);
        for (int i = 0; i < n; ++i) byTin[i] = i + 1;
        sort(byTin.begin(), byTin.end(), [](int a, int b) { return tin[a] < tin[b]; });
        multiset<int> ms;
        int ptr = 0;
        for (int k = 0; k < n; ++k) {
            int u = byTin[k];
            while (ptr < n && tout[byTout[ptr]] < tin[u]) {
                ms.insert(sub[byTout[ptr]]);
                ++ptr;
            }
            int s = sub[u];
            if (s >= n || ms.empty()) continue;
            int target = (n - s) / 2;
            if (target <= 0) target = 1;
            int y = closestInSet(ms, target);
            if (y > 0) consider(s, y, n - s - y);
        }
    }
    // case b sweep: later disjoint nodes
    {
        vector<int> byTinRev(n);
        for (int i = 0; i < n; ++i) byTinRev[i] = i + 1;
        sort(byTinRev.begin(), byTinRev.end(), [](int a, int b) { return tin[a] > tin[b]; });
        vector<int> byToutRev(n);
        for (int i = 0; i < n; ++i) byToutRev[i] = i + 1;
        sort(byToutRev.begin(), byToutRev.end(), [](int a, int b) { return tout[a] > tout[b]; });
        multiset<int> ms;
        int ptr = 0;
        for (int k = 0; k < n; ++k) {
            int u = byToutRev[k];
            while (ptr < n && tin[byTinRev[ptr]] > tout[u]) {
                ms.insert(sub[byTinRev[ptr]]);
                ++ptr;
            }
            int s = sub[u];
            if (s >= n || ms.empty()) continue;
            int target = (n - s) / 2;
            if (target <= 0) target = 1;
            int y = closestInSet(ms, target);
            if (y > 0) consider(s, y, n - s - y);
        }
    }
    printf("%lld\n", bestDiff);
    return 0;
}
