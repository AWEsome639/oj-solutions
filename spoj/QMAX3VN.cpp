#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);
static const int MAXNODE = 100005;
static int lc[MAXNODE], rc[MAXNODE], sz[MAXNODE];
static unsigned int prio[MAXNODE];
static ll val_[MAXNODE], mx_[MAXNODE];
static int nodes = 0;
static mt19937 rng(931847123);

static void pull(int x) {
    sz[x] = sz[lc[x]] + 1 + sz[rc[x]];
    ll m = val_[x];
    if (lc[x] && mx_[lc[x]] > m) m = mx_[lc[x]];
    if (rc[x] && mx_[rc[x]] > m) m = mx_[rc[x]];
    mx_[x] = m;
}
static int newNode(ll v) {
    int x = ++nodes;
    lc[x] = rc[x] = 0;
    sz[x] = 1;
    prio[x] = rng();
    val_[x] = mx_[x] = v;
    return x;
}
static int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (prio[a] > prio[b]) {
        rc[a] = mergeTreap(rc[a], b);
        pull(a);
        return a;
    } else {
        lc[b] = mergeTreap(a, lc[b]);
        pull(b);
        return b;
    }
}
static void splitTreap(int t, int k, int& a, int& b) {
    if (!t) { a = b = 0; return; }
    if (sz[lc[t]] >= k) {
        splitTreap(lc[t], k, a, lc[t]);
        b = t;
        pull(b);
    } else {
        splitTreap(rc[t], k - sz[lc[t]] - 1, rc[t], b);
        a = t;
        pull(a);
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int root = 0;
    string out;
    out.reserve(1 << 20);
    for (int i = 0; i < n; i++) {
        char op[4];
        long long x, y;
        scanf("%s %lld %lld", op, &x, &y);
        if (op[0] == 'A') {
            int a, b;
            splitTreap(root, (int)y - 1, a, b);
            root = mergeTreap(mergeTreap(a, newNode(x)), b);
        } else {
            int a, b, mid, c;
            splitTreap(root, (int)x - 1, a, b);
            splitTreap(b, (int)(y - x + 1), mid, c);
            out += to_string(mx_[mid]);
            out.push_back('\n');
            root = mergeTreap(a, mergeTreap(mid, c));
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
