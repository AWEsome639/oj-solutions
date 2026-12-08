// UOJ #1035 【UR #33】双子之争  —  standard IO, single main
// Model: P-shots = zeros that see an empty queue of pending ones (greedy "1 cancels next 0"),
// Q-shots = ones that see an empty queue of pending zeros.  Aries wins iff TA(b) < TB(a),
// where TA(k) is the position of the k-th P-shot inside [l,r] (INF if none) and TB(k) the
// k-th Q-shot.  Both k-th positions found by a left-to-right segment-tree descent.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <climits>
#include <string>
#include <vector>
#include <algorithm>

static const int MAXN = 200005;
struct Sum { int sa, pa, sb, pb; };   // A: '1' opens / '0' closes ; B: '0' opens / '1' closes
static Sum tr[4 * MAXN];
static char s[MAXN];

static inline Sum mergeSum(const Sum &L, const Sum &R) {
    Sum t;
    int c1 = L.pa < R.sa ? L.pa : R.sa;
    t.sa = L.sa + R.sa - c1;
    t.pa = L.pa + R.pa - c1;
    int c2 = L.pb < R.sb ? L.pb : R.sb;
    t.sb = L.sb + R.sb - c2;
    t.pb = L.pb + R.pb - c2;
    return t;
}

static void build(int node, int nl, int nr) {
    if (nl == nr) {
        if (s[nl] == '0') { tr[node].sa = 1; tr[node].pa = 0; tr[node].sb = 0; tr[node].pb = 1; }
        else              { tr[node].sa = 0; tr[node].pa = 1; tr[node].sb = 1; tr[node].pb = 0; }
        return;
    }
    int mid = (nl + nr) >> 1;
    build(node << 1, nl, mid);
    build(node << 1 | 1, mid + 1, nr);
    tr[node] = mergeSum(tr[node << 1], tr[node << 1 | 1]);
}

static void update(int node, int nl, int nr, int pos) {
    if (nl == nr) {
        if (s[nl] == '0') { tr[node].sa = 1; tr[node].pa = 0; tr[node].sb = 0; tr[node].pb = 1; }
        else              { tr[node].sa = 0; tr[node].pa = 1; tr[node].sb = 1; tr[node].pb = 0; }
        return;
    }
    int mid = (nl + nr) >> 1;
    if (pos <= mid) update(node << 1, nl, mid, pos);
    else            update(node << 1 | 1, mid + 1, nr, pos);
    tr[node] = mergeSum(tr[node << 1], tr[node << 1 | 1]);
}

static long long gK, gC;      // remaining k, pending count
static int gPos, gWhich;
static bool gFound;

static void proc(int node, int nl, int nr, int ql, int qr) {
    if (gFound) return;
    if (qr < nl || nr < ql) return;
    if (ql <= nl && nr <= qr) {
        int shots0 = gWhich ? tr[node].sb : tr[node].sa;
        int pend0  = gWhich ? tr[node].pb : tr[node].pa;
        long long shots = (long long)shots0 > gC ? shots0 - gC : 0;
        if (shots < gK) {
            gK -= shots;
            gC = (gC > shots0 ? gC - shots0 : 0) + pend0;
            return;
        }
        if (nl == nr) { gPos = nl; gFound = true; return; }
        int mid = (nl + nr) >> 1;
        proc(node << 1, nl, mid, ql, qr);
        if (!gFound) proc(node << 1 | 1, mid + 1, nr, ql, qr);
        return;
    }
    int mid = (nl + nr) >> 1;
    proc(node << 1, nl, mid, ql, qr);
    if (gFound) return;
    proc(node << 1 | 1, mid + 1, nr, ql, qr);
}

// position of the k-th shot of kind which (0 = Aries/P-shots, 1 = Aqua/Q-shots) in [ql,qr]; -1 = absent
static int findKth(int n, int ql, int qr, int which, long long k) {
    gFound = false; gK = k; gC = 0; gPos = -1; gWhich = which;
    proc(1, 1, n, ql, qr);
    return gFound ? gPos : -1;
}

int main(void) {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    scanf("%s", s + 1);
    build(1, 1, n);
    std::string out;
    out.reserve((size_t)q * 7);
    for (int i = 0; i < q; ++i) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int p;
            scanf("%d", &p);
            s[p] = (s[p] == '0' ? '1' : '0');
            update(1, 1, n, p);
        } else {
            int l, r;
            long long x, y;
            scanf("%d %d %lld %lld", &l, &r, &x, &y);
            int TA = (y > (long long)n) ? -1 : findKth(n, l, r, 0, y);
            int TB = (x > (long long)n) ? -1 : findKth(n, l, r, 1, x);
            if (TA >= 0 && (TB < 0 || TA < TB)) out += "Aries\n";
            else if (TB >= 0 && (TA < 0 || TB < TA)) out += "Aqua\n";
            else out += "Draw\n";
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
