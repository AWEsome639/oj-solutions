#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);
static const int MAXNODE = 200005;
static int lc[MAXNODE], rc[MAXNODE], sz[MAXNODE];
static unsigned int prio[MAXNODE];
static ll val_[MAXNODE], sum_[MAXNODE], pref_[MAXNODE], suff_[MAXNODE], best_[MAXNODE];
static int nodes = 0;
static mt19937 rng(712367821);

struct Info {
    ll sum, pref, suff, best;
    bool valid;
};
static Info getInfo(int x) {
    if (!x) return {0, NEG, NEG, NEG, false};
    return {sum_[x], pref_[x], suff_[x], best_[x], true};
}
static Info combine(const Info& A, const Info& B) {
    if (!A.valid) return B;
    if (!B.valid) return A;
    Info C;
    C.valid = true;
    C.sum = A.sum + B.sum;
    C.pref = max(A.pref, A.sum + B.pref);
    C.suff = max(B.suff, B.sum + A.suff);
    C.best = max(max(A.best, B.best), A.suff + B.pref);
    return C;
}
static void pull(int x) {
    sz[x] = sz[lc[x]] + 1 + sz[rc[x]];
    Info a = getInfo(lc[x]);
    Info m = {val_[x], val_[x], val_[x], val_[x], true};
    Info b = getInfo(rc[x]);
    Info res = combine(combine(a, m), b);
    sum_[x] = res.sum;
    pref_[x] = res.pref;
    suff_[x] = res.suff;
    best_[x] = res.best;
}
static int newNode(ll v) {
    int x = ++nodes;
    lc[x] = rc[x] = 0;
    sz[x] = 1;
    prio[x] = rng();
    val_[x] = sum_[x] = pref_[x] = suff_[x] = best_[x] = v;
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
static void splitTreap(int t, int k, int& a, int& b) { // first k elements -> a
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
    int N;
    if (scanf("%d", &N) != 1) return 0;
    sz[0] = 0;
    int root = 0;
    for (int i = 0; i < N; i++) {
        ll v;
        scanf("%lld", &v);
        root = mergeTreap(root, newNode(v));
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        char op[4];
        scanf("%s", op);
        if (op[0] == 'I') {
            int x; ll y;
            scanf("%d %lld", &x, &y);
            int a, b;
            splitTreap(root, x - 1, a, b);
            root = mergeTreap(mergeTreap(a, newNode(y)), b);
        } else if (op[0] == 'D') {
            int x;
            scanf("%d", &x);
            int a, b, mid, c;
            splitTreap(root, x - 1, a, b);
            splitTreap(b, 1, mid, c);
            root = mergeTreap(a, c);
        } else if (op[0] == 'R') {
            int x; ll y;
            scanf("%d %lld", &x, &y);
            int a, b, mid, c;
            splitTreap(root, x - 1, a, b);
            splitTreap(b, 1, mid, c);
            val_[mid] = y;
            pull(mid);
            root = mergeTreap(a, mergeTreap(mid, c));
        } else {
            int x, y;
            scanf("%d %d", &x, &y);
            int a, b, mid, c;
            splitTreap(root, x - 1, a, b);
            splitTreap(b, y - x + 1, mid, c);
            printf("%lld\n", best_[mid]);
            root = mergeTreap(a, mergeTreap(mid, c));
        }
    }
    return 0;
}
