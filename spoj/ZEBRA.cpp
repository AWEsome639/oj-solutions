#include <bits/stdc++.h>
using namespace std;

struct Ped { long double x, c; int cid; };

struct SegTree {
    int n;
    vector<int> mx, lazy;
    SegTree(int sz) {
        n = 1;
        while (n < sz) n <<= 1;
        mx.assign(2 * n, 0);
        lazy.assign(2 * n, 0);
    }
    void apply(int node, int val) { mx[node] += val; lazy[node] += val; }
    void push(int node) {
        if (lazy[node]) {
            apply(node * 2, lazy[node]);
            apply(node * 2 + 1, lazy[node]);
            lazy[node] = 0;
        }
    }
    void add(int l, int r, int val) {
        if (l > r) return;
        add(1, 0, n - 1, l, r, val);
    }
    void add(int node, int nl, int nr, int ql, int qr, int val) {
        if (ql <= nl && nr <= qr) { apply(node, val); return; }
        push(node);
        int mid = (nl + nr) / 2;
        if (ql <= mid) add(node * 2, nl, mid, ql, qr, val);
        if (qr > mid) add(node * 2 + 1, mid + 1, nr, ql, qr, val);
        mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
    }
    int query(int l, int r) {
        if (l > r) return -1000000000;
        return query(1, 0, n - 1, l, r);
    }
    int query(int node, int nl, int nr, int ql, int qr) {
        if (ql <= nl && nr <= qr) return mx[node];
        push(node);
        int mid = (nl + nr) / 2;
        int res = -1000000000;
        if (ql <= mid) res = max(res, query(node * 2, nl, mid, ql, qr));
        if (qr > mid) res = max(res, query(node * 2 + 1, mid + 1, nr, ql, qr));
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const long double PI = acosl(-1.0L);
    const long double INF = 1e30L;
    const long double EPS = 1e-9L;
    while (T--) {
        int n;
        long long w, v;
        cin >> n >> w >> v;
        map<long long, vector<Ped>> groups;
        vector<char> startPresent(20001, 0);
        for (int i = 0; i < n; ++i) {
            long long x, ti, ai;
            cin >> x >> ti >> ai;
            if (x >= -10000 && x <= 10000) startPresent[x + 10000] = 1;
            long double rad = (long double)ai * PI / 10800.0L;
            long double c = (long double)x + (long double)w * tanl(rad);
            groups[ti].push_back({(long double)x, c, 0});
        }
        int ans = 0;
        for (auto &kv : groups) {
            long long t = kv.first;
            if (w > v * t) continue;
            long double wl = (long double)w;
            long double vl = (long double)v;
            long double val = (vl * t) * (vl * t) - wl * wl;
            if (val < 0) val = 0;
            long double Smax = sqrtl(val);
            auto &vec = kv.second;
            int m = (int)vec.size();
            // cluster c values within EPS
            vector<pair<long double,int>> ord;
            ord.reserve(m);
            for (int i = 0; i < m; ++i) ord.push_back({vec[i].c, i});
            sort(ord.begin(), ord.end(), [](const auto &a, const auto &b){ return a.first < b.first; });
            vector<long double> cvals;
            for (int i = 0; i < m; ++i) {
                if (cvals.empty() || ord[i].first - cvals.back() > EPS) {
                    cvals.push_back(ord[i].first);
                }
                vec[ord[i].second].cid = (int)cvals.size() - 1;
            }
            int K = (int)cvals.size();
            SegTree st(2 * K + 1);
            bool verticalOnly = (w == v * t);
            if (verticalOnly) {
                for (int i = 0; i < K; ++i) {
                    long double ci = cvals[i];
                    long double r = roundl(ci);
                    if (fabsl(ci - r) < EPS) {
                        long long iv = (long long)r;
                        if (iv >= -10000 && iv <= 10000 && startPresent[(int)iv + 10000]) {
                            st.add(2 * i + 1, 2 * i + 1, -1000000);
                        }
                    }
                }
            }
            for (int i = 0; i < m; ++i) {
                int idx = vec[i].cid;
                st.add(2 * idx + 1, 2 * K, 1);
            }
            sort(vec.begin(), vec.end(), [](const Ped &a, const Ped &b) { return a.x < b.x; });
            auto queryRange = [&](long double L, long double R) {
                if (L + EPS >= R - EPS) return;
                int a = (int)(upper_bound(cvals.begin(), cvals.end(), L + EPS) - cvals.begin());
                int b = (int)(lower_bound(cvals.begin(), cvals.end(), R - EPS) - cvals.begin());
                int lo = 2 * a;
                int hi = 2 * b;
                if (lo <= hi) ans = max(ans, st.query(lo, hi));
            };
            queryRange(-INF, vec[0].x + Smax);
            for (int i = 0; i < m; ++i) {
                int idx = vec[i].cid;
                st.add(0, 2 * idx, 1);
                st.add(2 * idx + 2, 2 * K, -1);
                long double L = vec[i].x - Smax;
                long double R = (i + 1 < m) ? (vec[i + 1].x + Smax) : INF;
                queryRange(L, R);
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
