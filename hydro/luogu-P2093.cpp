#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
};

struct Node {
    long long x, y;
    long long minx, maxx, miny, maxy;
    int l, r;
    int minId;
};

struct Item {
    long long d;
    int id;
};

static inline bool better(const Item &a, const Item &b) {
    if (a.d != b.d) return a.d > b.d;
    return a.id < b.id;
}

struct HeapCmp {
    bool operator()(const Item &a, const Item &b) const {
        return better(a, b);
    }
};

class KDTree {
public:
    int n;
    int root;
    vector<Point> p;
    vector<Node> tr;
    vector<int> idx;

    KDTree(int n_) : n(n_), root(0), p(n_ + 1), tr(n_ + 1), idx(n_) {}

    int build(int l, int r, int dep) {
        if (l >= r) return 0;
        int mid = (l + r) >> 1;
        if (dep & 1) {
            nth_element(idx.begin() + l, idx.begin() + mid, idx.begin() + r,
                [this](int a, int b) {
                    if (p[a].y != p[b].y) return p[a].y < p[b].y;
                    if (p[a].x != p[b].x) return p[a].x < p[b].x;
                    return a < b;
                });
        } else {
            nth_element(idx.begin() + l, idx.begin() + mid, idx.begin() + r,
                [this](int a, int b) {
                    if (p[a].x != p[b].x) return p[a].x < p[b].x;
                    if (p[a].y != p[b].y) return p[a].y < p[b].y;
                    return a < b;
                });
        }
        int u = idx[mid];
        tr[u].x = p[u].x;
        tr[u].y = p[u].y;
        tr[u].l = build(l, mid, dep + 1);
        tr[u].r = build(mid + 1, r, dep + 1);
        pull(u);
        return u;
    }

    void init() {
        iota(idx.begin(), idx.end(), 1);
        root = build(0, n, 0);
    }

    void pull(int u) {
        Node &t = tr[u];
        t.minx = t.maxx = t.x;
        t.miny = t.maxy = t.y;
        t.minId = u;
        if (t.l) {
            const Node &a = tr[t.l];
            if (a.minx < t.minx) t.minx = a.minx;
            if (a.maxx > t.maxx) t.maxx = a.maxx;
            if (a.miny < t.miny) t.miny = a.miny;
            if (a.maxy > t.maxy) t.maxy = a.maxy;
            if (a.minId < t.minId) t.minId = a.minId;
        }
        if (t.r) {
            const Node &b = tr[t.r];
            if (b.minx < t.minx) t.minx = b.minx;
            if (b.maxx > t.maxx) t.maxx = b.maxx;
            if (b.miny < t.miny) t.miny = b.miny;
            if (b.maxy > t.maxy) t.maxy = b.maxy;
            if (b.minId < t.minId) t.minId = b.minId;
        }
    }

    inline long long maxDistSq(int u, long long px, long long py) const {
        const Node &t = tr[u];
        long long dx1 = px - t.minx;
        if (dx1 < 0) dx1 = -dx1;
        long long dx2 = px - t.maxx;
        if (dx2 < 0) dx2 = -dx2;
        long long dy1 = py - t.miny;
        if (dy1 < 0) dy1 = -dy1;
        long long dy2 = py - t.maxy;
        if (dy2 < 0) dy2 = -dy2;
        long long dx = dx1 > dx2 ? dx1 : dx2;
        long long dy = dy1 > dy2 ? dy1 : dy2;
        return dx * dx + dy * dy;
    }

    int query(long long px, long long py, int k) const {
        priority_queue<Item, vector<Item>, HeapCmp> pq;
        int st[128];
        int top = 0;
        st[top++] = root;

        while (top) {
            int u = st[--top];

            if ((int)pq.size() == k) {
                long long md = maxDistSq(u, px, py);
                const Item &w = pq.top();
                if (md < w.d) continue;
                if (md == w.d && tr[u].minId >= w.id) continue;
            }

            long long dx = px - tr[u].x;
            if (dx < 0) dx = -dx;
            long long dy = py - tr[u].y;
            if (dy < 0) dy = -dy;
            Item cur;
            cur.d = dx * dx + dy * dy;
            cur.id = u;

            if ((int)pq.size() < k) {
                pq.push(cur);
            } else if (better(cur, pq.top())) {
                pq.pop();
                pq.push(cur);
            }

            int a = tr[u].l;
            int b = tr[u].r;
            if (a && b) {
                long long da = maxDistSq(a, px, py);
                long long db = maxDistSq(b, px, py);
                bool takeA;
                if (da != db) takeA = da > db;
                else takeA = tr[a].minId < tr[b].minId;
                if (takeA) {
                    st[top++] = b;
                    st[top++] = a;
                } else {
                    st[top++] = a;
                    st[top++] = b;
                }
            } else if (a) {
                st[top++] = a;
            } else if (b) {
                st[top++] = b;
            }
        }

        return pq.top().id;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    KDTree kd(n);
    for (int i = 1; i <= n; ++i) {
        scanf("%lld %lld", &kd.p[i].x, &kd.p[i].y);
    }
    kd.init();

    int m;
    scanf("%d", &m);
    while (m--) {
        long long px, py;
        int k;
        scanf("%lld %lld %d", &px, &py, &k);
        printf("%d\n", kd.query(px, py, k));
    }
    return 0;
}
