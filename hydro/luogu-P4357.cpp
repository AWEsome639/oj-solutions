#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;

struct Point {
    long long x, y;
};

struct Node {
    long long x, y;
    long long mnx, mxx, mny, mxy;
    int l, r;
};

Point pt[MAXN];
Node tr[MAXN];
int dim;

bool pointCmp(const Point &a, const Point &b) {
    if (dim == 0) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    }
    if (a.y != b.y) return a.y < b.y;
    return a.x < b.x;
}

inline void pull(int u) {
    int l = tr[u].l;
    int r = tr[u].r;

    tr[u].mnx = tr[u].mxx = tr[u].x;
    tr[u].mny = tr[u].mxy = tr[u].y;

    if (l) {
        tr[u].mnx = min(tr[u].mnx, tr[l].mnx);
        tr[u].mxx = max(tr[u].mxx, tr[l].mxx);
        tr[u].mny = min(tr[u].mny, tr[l].mny);
        tr[u].mxy = max(tr[u].mxy, tr[l].mxy);
    }
    if (r) {
        tr[u].mnx = min(tr[u].mnx, tr[r].mnx);
        tr[u].mxx = max(tr[u].mxx, tr[r].mxx);
        tr[u].mny = min(tr[u].mny, tr[r].mny);
        tr[u].mxy = max(tr[u].mxy, tr[r].mxy);
    }
}

int build(int l, int r, int dep) {
    if (l > r) return 0;

    int mid = (l + r) >> 1;
    dim = dep & 1;
    nth_element(pt + l, pt + mid, pt + r + 1, pointCmp);

    tr[mid].x = pt[mid].x;
    tr[mid].y = pt[mid].y;
    tr[mid].l = build(l, mid - 1, dep ^ 1);
    tr[mid].r = build(mid + 1, r, dep ^ 1);

    pull(mid);
    return mid;
}

priority_queue<long long, vector<long long>, greater<long long> > best;
int need;

inline long long dist2(long long x1, long long y1, long long x2, long long y2) {
    long long dx = x1 - x2;
    long long dy = y1 - y2;
    return dx * dx + dy * dy;
}

inline long long farBound(int u, long long x, long long y) {
    long long dx = tr[u].mnx - x;
    long long tmp = tr[u].mxx - x;
    if (dx < 0) dx = -dx;
    if (tmp < 0) tmp = -tmp;
    if (tmp > dx) dx = tmp;

    long long dy = tr[u].mny - y;
    tmp = tr[u].mxy - y;
    if (dy < 0) dy = -dy;
    if (tmp < 0) tmp = -tmp;
    if (tmp > dy) dy = tmp;

    return dx * dx + dy * dy;
}

void query(int u, long long x, long long y) {
    if (!u) return;

    long long d = dist2(tr[u].x, tr[u].y, x, y);
    if ((int)best.size() < need) {
        best.push(d);
    } else if (d > best.top()) {
        best.pop();
        best.push(d);
    }

    int l = tr[u].l;
    int r = tr[u].r;
    long long bl = l ? farBound(l, x, y) : -1;
    long long br = r ? farBound(r, x, y) : -1;

    if (bl >= br) {
        if (l && ((int)best.size() < need || bl > best.top())) {
            query(l, x, y);
        }
        if (r && ((int)best.size() < need || br > best.top())) {
            query(r, x, y);
        }
    } else {
        if (r && ((int)best.size() < need || br > best.top())) {
            query(r, x, y);
        }
        if (l && ((int)best.size() < need || bl > best.top())) {
            query(l, x, y);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; ++i) {
        cin >> pt[i].x >> pt[i].y;
    }

    int root = build(1, n, 0);
    need = 2 * k;

    for (int i = 1; i <= n; ++i) {
        query(root, pt[i].x, pt[i].y);
    }

    cout << best.top() << '\n';
    return 0;
}
