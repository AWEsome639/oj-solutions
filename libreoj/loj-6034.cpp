#include <bits/stdc++.h>
using namespace std;

const int XMAX = 100000;

struct Line {
    bool has;
    double k, b;
    Line() : has(false), k(0), b(0) {}
    Line(double k_, double b_) : has(true), k(k_), b(b_) {}
    double eval(double x) const { return k * x + b; }
};

vector<Line> tree;

void lichao(int node, int nl, int nr, Line nw) {
    int mid = (nl + nr) / 2;
    if (!tree[node].has) { tree[node] = nw; return; }
    bool left = nw.eval(nl) > tree[node].eval(nl);
    bool midd = nw.eval(mid) > tree[node].eval(mid);
    bool right = nw.eval(nr) > tree[node].eval(nr);
    if (midd) swap(tree[node], nw);
    if (nl == nr) return;
    if (left != midd) lichao(node * 2, nl, mid, nw);
    else if (right != midd) lichao(node * 2 + 1, mid + 1, nr, nw);
}

void insert(int node, int nl, int nr, int ql, int qr, Line nw) {
    if (ql > nr || qr < nl) return;
    if (ql <= nl && nr <= qr) { lichao(node, nl, nr, nw); return; }
    int mid = (nl + nr) / 2;
    insert(node * 2, nl, mid, ql, qr, nw);
    insert(node * 2 + 1, mid + 1, nr, ql, qr, nw);
}

double query(int node, int nl, int nr, int x) {
    double res = tree[node].has ? tree[node].eval(x) : -1e18;
    if (nl == nr) return res;
    int mid = (nl + nr) / 2;
    if (x <= mid) res = max(res, query(node * 2, nl, mid, x));
    else res = max(res, query(node * 2 + 1, mid + 1, nr, x));
    return res;
}

void addSegment(int x1, int y1, int x2, int y2) {
    int l = max(1, min(x1, x2));
    int r = min(XMAX, max(x1, x2));
    if (l > r) return;
    if (x1 == x2) {
        int y = max(y1, y2);
        insert(1, 1, XMAX, l, r, Line(0, (double)y));
        return;
    }
    double k = (double)(y2 - y1) / (double)(x2 - x1);
    double b = (double)y1 - k * (double)x1;
    insert(1, 1, XMAX, l, r, Line(k, b));
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    tree.assign(4 * XMAX + 5, Line());
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        addSegment(x1, y1, x2, y2);
    }
    for (int i = 0; i < m; i++) {
        int op;
        scanf("%d", &op);
        if (op == 0) {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            addSegment(x1, y1, x2, y2);
        } else {
            int x0;
            scanf("%d", &x0);
            double ans = query(1, 1, XMAX, x0);
            if (ans < 0) ans = 0;
            printf("%.10g\n", ans);
        }
    }
    return 0;
}
// Time: O((n+m) log^2 XMAX), Memory: O(XMAX)
