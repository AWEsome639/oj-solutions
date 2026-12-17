#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Rect {
    ll x1, y1, x2, y2;
    Rect() {}
    Rect(ll a, ll b, ll c, ll d) : x1(a), y1(b), x2(c), y2(d) {}
};

struct Op {
    char type;          // 'I', 'D', 'Q'
    ll x1, y1, x2, y2;  // rect for I/D, query rect for Q
    int id;             // rect id for I/D (0-based), query id for Q
    int val;            // +1 insert, -1 erase, 0 query (or skipped delete)
    Op() {}
    Op(char t_, ll a, ll b, ll c, ll d, int id_, int v_)
        : type(t_), x1(a), y1(b), x2(c), y2(d), id(id_), val(v_) {}
};

struct Fenwick {
    int n;
    vector<int> t;
    Fenwick() : n(0) {}
    void init(int n_) {
        n = n_;
        t.assign(n + 1, 0);
    }
    inline void add(int i, int v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    inline int sumPrefix(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

struct Ev {
    ll key;
    int val;   // !=0 : update (+1/-1); ==0 : query
    int qid;   // for query
    int a, b;  // update: a=rank(y2), b=rank(y1); query: a=count(y<T), b=count(y<=B)
    Ev() {}
    Ev(ll k_, int v_, int q_, int a_, int b_) : key(k_), val(v_), qid(q_), a(a_), b(b_) {}
};

static vector<Ev> ev, tmpEv;
static Fenwick bitUp, bitDown;
static int insTotal;
static vector<int> *gAns;

// CDQ over time: left-half updates contribute to right-half queries with ev.upd.key < ev.qry.key.
// For such updates, add count(y2 < q.y1) + count(y1 > q.y2) to ans[qid].
static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; ++j) {
        while (i <= mid && ev[i].key < ev[j].key) {
            if (ev[i].val != 0) {
                bitUp.add(ev[i].a, ev[i].val);
                bitDown.add(ev[i].b, ev[i].val);
                insTotal += ev[i].val;
            }
            ++i;
        }
        if (ev[j].val == 0) {
            int up = bitUp.sumPrefix(ev[j].a);       // y2 < q.y1
            int le = bitDown.sumPrefix(ev[j].b);     // y1 <= q.y2
            int down = insTotal - le;                // y1 > q.y2
            (*gAns)[ev[j].qid] += up + down;
        }
    }
    for (int k = l; k < i; ++k) {
        if (ev[k].val != 0) {
            bitUp.add(ev[k].a, -ev[k].val);
            bitDown.add(ev[k].b, -ev[k].val);
            insTotal -= ev[k].val;
        }
    }
    int p = l, q = mid + 1, t = l;
    while (p <= mid && q <= r) {
        if (ev[p].key <= ev[q].key) tmpEv[t++] = ev[p++];
        else tmpEv[t++] = ev[q++];
    }
    while (p <= mid) tmpEv[t++] = ev[p++];
    while (q <= r) tmpEv[t++] = ev[q++];
    for (int k = l; k <= r; ++k) ev[k] = tmpEv[k];
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Op> ops;
    ops.reserve(n);
    vector<Rect> rects;
    rects.reserve(n);
    vector<char> alive;
    alive.reserve(n);

    // coordinate lists for 1D sweeps
    vector<ll> xs, ys;
    xs.reserve(2 * n);
    ys.reserve(2 * n);

    int qcnt = 0;
    for (int i = 0; i < n; ++i) {
        char t;
        scanf(" %c", &t);
        if (t == 'I') {
            ll x1, y1, x2, y2;
            scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
            int rid = (int)rects.size();
            rects.push_back(Rect(x1, y1, x2, y2));
            alive.push_back(1);
            ops.push_back(Op('I', x1, y1, x2, y2, rid, 1));
            xs.push_back(x1); xs.push_back(x2);
            ys.push_back(y1); ys.push_back(y2);
        } else if (t == 'D') {
            int x;
            scanf("%d", &x);
            --x;
            if (x >= 0 && x < (int)rects.size() && alive[x]) {
                alive[x] = 0;
                Rect r = rects[x];
                ops.push_back(Op('D', r.x1, r.y1, r.x2, r.y2, x, -1));
            } else {
                // deleting an inactive/nonexistent lord: no effect
                ops.push_back(Op('D', 0, 0, 0, 0, -1, 0));
            }
        } else {
            ll x1, y1, x2, y2;
            scanf("%lld %lld %lld %lld", &x1, &y1, &x2, &y2);
            ops.push_back(Op('Q', x1, y1, x2, y2, qcnt++, 0));
        }
    }

    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    vector<int> ans(qcnt, 0);
    Fenwick bx2, bx1, by2, by1;
    int nx = (int)xs.size(), ny = (int)ys.size();
    bx2.init(nx); bx1.init(nx); by2.init(ny); by1.init(ny);
    int active = 0;
    auto rankOf = [](const vector<ll> &v, ll x) -> int {
        return (int)(lower_bound(v.begin(), v.end(), x) - v.begin()) + 1;
    };
    for (int i = 0; i < (int)ops.size(); ++i) {
        Op &o = ops[i];
        if (o.val != 0) {
            int rx1 = rankOf(xs, o.x1), rx2 = rankOf(xs, o.x2);
            int ry1 = rankOf(ys, o.y1), ry2 = rankOf(ys, o.y2);
            bx2.add(rx2, o.val);
            bx1.add(rx1, o.val);
            by2.add(ry2, o.val);
            by1.add(ry1, o.val);
            active += o.val;
        } else if (o.type == 'Q') {
            // x-disjoint: r < L  or  l > R
            int leftCnt = bx2.sumPrefix((int)(lower_bound(xs.begin(), xs.end(), o.x1) - xs.begin()));
            int rightCnt = active - bx1.sumPrefix((int)(upper_bound(xs.begin(), xs.end(), o.x2) - xs.begin()));
            // y-disjoint: b < T  or  t > B
            int upCnt = by2.sumPrefix((int)(lower_bound(ys.begin(), ys.end(), o.y1) - ys.begin()));
            int downCnt = active - by1.sumPrefix((int)(upper_bound(ys.begin(), ys.end(), o.y2) - ys.begin()));
            ans[o.id] = active - leftCnt - rightCnt - upCnt - downCnt;
        }
    }

    // CDQ pass 1: x-left (x2 < L), add back y-disjoint pairs
    // CDQ pass 2: x-right (x1 > R  <=>  -x1 < -R), add back y-disjoint pairs
    for (int pass = 0; pass < 2; ++pass) {
        ev.clear();
        ev.reserve(ops.size());
        for (int i = 0; i < (int)ops.size(); ++i) {
            const Op &o = ops[i];
            if (o.type == 'Q') {
                ll key = (pass == 0) ? o.x1 : -o.x2;
                int a = (int)(lower_bound(ys.begin(), ys.end(), o.y1) - ys.begin()); // count < y1
                int b = (int)(upper_bound(ys.begin(), ys.end(), o.y2) - ys.begin()); // count <= y2
                ev.push_back(Ev(key, 0, o.id, a, b));
            } else if (o.val != 0) {
                ll key = (pass == 0) ? o.x2 : -o.x1;
                int a = rankOf(ys, o.y2); // for bitUp
                int b = rankOf(ys, o.y1); // for bitDown
                ev.push_back(Ev(key, o.val, -1, a, b));
            }
        }
        tmpEv.resize(ev.size());
        bitUp.init(ny);
        bitDown.init(ny);
        insTotal = 0;
        gAns = &ans;
        if (!ev.empty()) cdq(0, (int)ev.size() - 1);
    }

    // output
    string out;
    out.reserve(qcnt * 8);
    for (int i = 0; i < qcnt; ++i) {
        char buf[24];
        int len = snprintf(buf, sizeof(buf), "%d\n", ans[i]);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
