#include <bits/stdc++.h>
using namespace std;

static int n;

struct Pt {
    int r, c, idx, type; // type 0 = top-left, 1 = bottom-right
};

struct Ev {
    int x;
    int op; // 0 = remove, 1 = add
    int l, r;
    bool operator<(const Ev& o) const {
        if (x != o.x) return x < o.x;
        if (op != o.op) return op < o.op;
        return l < o.l;
    }
};

vector<int> ansTL; // ansTL[i] = matched BR index (0-based)

void fail() {
    printf("syntax error\n");
    exit(0);
}

void checkDir(const vector<int>& r1, const vector<int>& c1,
              const vector<int>& r2, const vector<int>& c2,
              bool swapAxes, const vector<int>& matchTL) {
    vector<Ev> ev;
    ev.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        int x1, x2, l, rr;
        if (!swapAxes) {
            x1 = c1[i];
            x2 = c2[matchTL[i]];
            l = r1[i];
            rr = r2[matchTL[i]];
        } else {
            x1 = r1[i];
            x2 = r2[matchTL[i]];
            l = c1[i];
            rr = c2[matchTL[i]];
        }
        Ev a;
        a.x = x1;
        a.op = 1;
        a.l = l;
        a.r = rr;
        ev.push_back(a);
        Ev b;
        b.x = x2 + 1;
        b.op = 0;
        b.l = l;
        b.r = rr;
        ev.push_back(b);
    }
    sort(ev.begin(), ev.end());

    int last[2] = {-1, -1};
    for (int i = 0; i < 2 * n; i++) {
        int op = ev[i].op;
        int o = last[op];
        if (o >= 0 && ev[o].x == ev[i].x) {
            if (ev[o].l == ev[i].l || ev[o].r >= ev[i].r) fail();
        }
        last[op] = i;
    }

    set<int> V;
    V.insert(0);
    V.insert(2000000005);
    for (int i = 0; i < 2 * n; i++) {
        if (ev[i].op == 0) {
            set<int>::iterator it = V.find(ev[i].l);
            if (it == V.end()) fail();
            if (ev[i].l != ev[i].r) {
                set<int>::iterator jt = next(it);
                if (jt == V.end() || *jt != ev[i].r) fail();
                V.erase(jt);
            }
            V.erase(it);
        } else {
            set<int>::iterator it = V.lower_bound(ev[i].l);
            if (it != V.end() && *it <= ev[i].r) fail();
            V.insert(ev[i].l);
            V.insert(ev[i].r);
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<int> r1(n), c1(n), r2(n), c2(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &r1[i], &c1[i]);
    for (int i = 0; i < n; i++) scanf("%d %d", &r2[i], &c2[i]);

    vector<Pt> pts;
    pts.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        Pt p;
        p.r = r1[i];
        p.c = c1[i];
        p.idx = i;
        p.type = 0;
        pts.push_back(p);
    }
    for (int i = 0; i < n; i++) {
        Pt p;
        p.r = r2[i];
        p.c = c2[i];
        p.idx = i;
        p.type = 1;
        pts.push_back(p);
    }
    sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b) {
        if (a.c != b.c) return a.c < b.c;
        if (a.r != b.r) return a.r < b.r;
        return a.type < b.type;
    });

    set<pair<int, int> > S; // (row, tl index)

    vector<int> matchTL(n, -1);
    for (int k = 0; k < 2 * n; k++) {
        const Pt& p = pts[k];
        if (p.type == 0) {
            set<pair<int, int> >::iterator it = S.lower_bound(make_pair(p.r, -1));
            if (it != S.end() && it->first == p.r) fail();
            S.insert(make_pair(p.r, p.idx));
        } else {
            int j = p.idx;
            set<pair<int, int> >::iterator it = S.upper_bound(make_pair(p.r, INT_MAX));
            if (it == S.begin()) fail();
            --it;
            int i = it->second;
            if (r1[i] > r2[j] || c1[i] > c2[j]) fail();
            matchTL[i] = j;
            S.erase(it);
        }
    }
    for (int i = 0; i < n; i++) if (matchTL[i] < 0) fail();

    checkDir(r1, c1, r2, c2, false, matchTL);
    checkDir(r1, c1, r2, c2, true, matchTL);

    string out;
    out.reserve(n * 8);
    for (int i = 0; i < n; i++) {
        out += to_string(matchTL[i] + 1);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
