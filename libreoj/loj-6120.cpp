#include <bits/stdc++.h>
using namespace std;

struct Op {
    char type;
    long long a, b, c, d;
    int id;
};

struct Fenwick {
    int n;
    vector<int> tr;
    Fenwick(int n) : n(n), tr(n + 1, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) tr[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += tr[i]; return s; }
};

int main() {
    int n;
    scanf("%d", &n);
    vector<Op> ops(n);
    vector<Op> rects;
    vector<long long> cl, cr, ct, cb;
    int idc = 0;
    for (int i = 0; i < n; i++) {
        char t;
        scanf(" %c", &t);
        if (t == 'I') {
            long long x1, y1, x2, y2;
            scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
            ops[i] = {'I', x1, y1, x2, y2, ++idc};
            rects.push_back(ops[i]);
            cl.push_back(x1); cr.push_back(x2); ct.push_back(y1); cb.push_back(y2);
        } else if (t == 'D') {
            int x;
            scanf("%d", &x);
            ops[i] = {'D', 0, 0, 0, 0, x};
        } else {
            long long x1, y1, x2, y2;
            scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
            ops[i] = {'Q', x1, y1, x2, y2, 0};
            cl.push_back(x1); cr.push_back(x2); ct.push_back(y1); cb.push_back(y2);
        }
    }
    sort(cl.begin(), cl.end()); cl.erase(unique(cl.begin(), cl.end()), cl.end());
    sort(cr.begin(), cr.end()); cr.erase(unique(cr.begin(), cr.end()), cr.end());
    sort(ct.begin(), ct.end()); ct.erase(unique(ct.begin(), ct.end()), ct.end());
    sort(cb.begin(), cb.end()); cb.erase(unique(cb.begin(), cb.end()), cb.end());

    Fenwick fl(cl.size()), fr(cr.size()), ft(ct.size()), fb(cb.size());
    vector<int> active(idc + 1, 0);
    int total = 0;

    auto idx = [](vector<long long> &v, long long x) {
        return (int)(lower_bound(v.begin(), v.end(), x) - v.begin()) + 1;
    };
    auto idxLessEq = [](vector<long long> &v, long long x) {
        return (int)(upper_bound(v.begin(), v.end(), x) - v.begin());
    };

    for (int i = 0; i < n; i++) {
        Op &o = ops[i];
        if (o.type == 'I') {
            fl.add(idx(cl, o.a), 1);
            fr.add(idx(cr, o.c), 1);
            ft.add(idx(ct, o.b), 1);
            fb.add(idx(cb, o.d), 1);
            active[o.id] = 1;
            total++;
        } else if (o.type == 'D') {
            Op &r = rects[o.id - 1];
            if (active[o.id]) {
                fl.add(idx(cl, r.a), -1);
                fr.add(idx(cr, r.c), -1);
                ft.add(idx(ct, r.b), -1);
                fb.add(idx(cb, r.d), -1);
                active[o.id] = 0;
                total--;
            }
        } else {
            // R right of Q: r < Lq ; R left: l > Rq ; R above: t > Bq ; R below: b < Tq
            int leftOf = fr.sum(idxLessEq(cr, o.a - 1));
            int rightOf = total - fl.sum(idxLessEq(cl, o.c));
            int above = total - ft.sum(idxLessEq(ct, o.d));
            int below = fb.sum(idxLessEq(cb, o.b - 1));
            printf("%d\n", total - leftOf - rightOf - above - below);
        }
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
