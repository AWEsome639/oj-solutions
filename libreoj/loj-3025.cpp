#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> t;
    const long long INF;
    SegTree(int sz, long long inf) : INF(inf) {
        n = 1;
        while (n < sz) n <<= 1;
        t.assign(2 * n, INF);
    }
    void update(int p, long long v) {
        p += n;
        t[p] = v;
        for (p >>= 1; p; p >>= 1) {
            long long a = t[p << 1], b = t[p << 1 | 1];
            t[p] = a < b ? a : b;
        }
    }
    // find any index in [0, qr] with value <= lim, else -1
    int findAny(int node, int l, int r, int qr, long long lim) const {
        if (l > qr || t[node] > lim) return -1;
        if (l == r) return l;
        int mid = (l + r) >> 1;
        int res = findAny(node << 1, l, mid, qr, lim);
        if (res != -1) return res;
        return findAny(node << 1 | 1, mid + 1, r, qr, lim);
    }
    int findPrefix(int qr, long long lim) const {
        if (qr < 0) return -1;
        return findAny(1, 0, n - 1, qr, lim);
    }
};

int main() {
    int n;
    long long m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    vector<long long> tim(n), fl(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &tim[i], &fl[i]);

    vector<long long> floors(fl.begin(), fl.end());
    sort(floors.begin(), floors.end());
    floors.erase(unique(floors.begin(), floors.end()), floors.end());
    int K = (int)floors.size();
    vector<vector<int> > groups(K);
    for (int i = 0; i < n; ++i) {
        int fi = (int)(lower_bound(floors.begin(), floors.end(), fl[i]) - floors.begin());
        groups[fi].push_back(i);
    }
    vector<int> head(K, 0);
    vector<long long> ans(n, 0);

    const long long INF = (long long)4e18;
    SegTree seg(K, INF);
    set<tuple<long long, int, int> > pending;
    for (int fi = 0; fi < K; ++fi) {
        if (!groups[fi].empty()) {
            int id = groups[fi][0];
            pending.insert(make_tuple(tim[id], id, fi));
            seg.update(fi, tim[id] + floors[fi]);
        }
    }

    long long curTime = 0;
    while (!pending.empty()) {
        set<tuple<long long, int, int> >::iterator it = pending.begin();
        long long tmin = get<0>(*it);
        int hfi = get<2>(*it);
        long long h = floors[hfi];
        long long s = curTime > tmin ? curTime : tmin;
        long long ansTime = s + 2 * h - 2;
        long long Kval = s + 2 * h - 1;

        while (true) {
            int fi = seg.findPrefix(hfi, Kval);
            if (fi < 0) break;
            long long T = Kval - floors[fi];
            vector<int> &vec = groups[fi];
            int oldId = vec[head[fi]];
            pending.erase(make_tuple(tim[oldId], oldId, fi));
            while (head[fi] < (int)vec.size()) {
                int id = vec[head[fi]];
                if (tim[id] <= T) {
                    ans[id] = ansTime;
                    head[fi]++;
                } else break;
            }
            if (head[fi] < (int)vec.size()) {
                int nid = vec[head[fi]];
                pending.insert(make_tuple(tim[nid], nid, fi));
                seg.update(fi, tim[nid] + floors[fi]);
            } else {
                seg.update(fi, INF);
            }
        }
        curTime = ansTime;
    }

    for (int i = 0; i < n; ++i) printf("%lld\n", ans[i]);
    return 0;
}
