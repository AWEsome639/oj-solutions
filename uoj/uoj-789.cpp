// UOJ 789 / CTS2023-WC2023 楼梯
// Model: L is a partition lam (non-increasing row lengths), hook(i,j)=1+X_i-Y_j
//        with X_i = lam_i + r - i, Y_j = r - lam'_j + j.  Cell (i,j) exists
//        iff X_i >= Y_j, so a pair with X_i-Y_j = q-1 (q>=1) is always legal.
// Task: q | p, find i,j with X_i - Y_j = q-1, else -1 -1.
// Structure: implicit treap of equal-value row blocks (prefix add / suffix clamp).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

static const int MAXN = 3000000;
static int lc[MAXN], rc[MAXN], pri[MAXN];
static ll val[MAXN], mn[MAXN], lz[MAXN];
static int cnt[MAXN], sz[MAXN];
static int pool = 0;

static inline int newNode(ll v, int c) {
    int x = ++pool;
    lc[x] = rc[x] = 0; pri[x] = rand();
    val[x] = mn[x] = v; cnt[x] = sz[x] = c; lz[x] = 0;
    return x;
}
static inline void apply(int x, ll d) { if (x) { val[x] += d; mn[x] += d; lz[x] += d; } }
static inline void push(int x) { if (lz[x]) { apply(lc[x], lz[x]); apply(rc[x], lz[x]); lz[x] = 0; } }
static inline void pull(int x) {
    sz[x] = sz[lc[x]] + cnt[x] + sz[rc[x]];
    ll m = val[x];
    if (lc[x] && mn[lc[x]] < m) m = mn[lc[x]];
    if (rc[x] && mn[rc[x]] < m) m = mn[rc[x]];
    mn[x] = m;
}
// split first k rows into a, rest into b
static void split(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    push(x);
    if (sz[lc[x]] >= k) { split(lc[x], k, a, lc[x]); b = x; pull(b); }
    else if (sz[lc[x]] + cnt[x] <= k) { split(rc[x], k - sz[lc[x]] - cnt[x], rc[x], b); a = x; pull(a); }
    else { // cut inside this block
        int inside = k - sz[lc[x]];
        int L = lc[x], R = rc[x];
        int mid2 = newNode(val[x], cnt[x] - inside);
        a = x; lc[x] = L; rc[x] = 0; cnt[x] = inside; pull(a);
        b = mid2; rc[b] = R; pull(b);
    }
}
static int mg(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] < pri[b]) { push(a); rc[a] = mg(rc[a], b); pull(a); return a; }
    else { push(b); lc[b] = mg(a, lc[b]); pull(b); return b; }
}
// --- clean boundary fix ---
static int joinFix(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    // find rightmost block value of a and leftmost of b; if equal, merge them
    int x = a, y = b;
    while (rc[x]) { push(x); x = rc[x]; }
    while (lc[y]) { push(y); y = lc[y]; }
    if (val[x] != val[y]) return mg(a, b);
    // split off last block of a (as x) and first block of b (as y)
    push(x); push(y);
    ll v = val[x]; int c = cnt[x] + cnt[y];
    int a1, a2, b1, b2;
    split(a, sz[a] - cnt[x], a1, a2);
    split(b, cnt[y], b1, b2);
    return mg(mg(a1, newNode(v, c)), b2);
}
static int r_cnt = 0; static int root = 0;

// enumerate blocks
static void enumBlocks(int x, vector<pair<ll,int> > &out) {
    if (!x) return;
    push(x);
    enumBlocks(lc[x], out);
    out.push_back(make_pair(val[x], cnt[x]));
    enumBlocks(rc[x], out);
}
static void truncRows(int k) { // keep first k rows
    int a, b; split(root, k, a, b);
    root = a;
}

int main() {
    srand(1234567);
    int m;
    if (scanf("%d", &m) != 1) return 0;
    root = 0; r_cnt = 0;
    struct Rec { int a; ll b; int rbefore; int ty; };
    vector<Rec> stk;
    stk.reserve(m + 1);
    vector<pair<ll,int> > blocks;
    char op[8];
    for (int ti = 0; ti < m; ti++) {
        scanf("%s", op);
        if (op[0] == '+') {
            ll a, b; scanf("%lld %lld", &a, &b);
            int rbefore = r_cnt;
            ll take = min<ll>(a, r_cnt);
            int t1, t2; split(root, (int)take, t1, t2);
            apply(t1, b);
            root = joinFix(t1, t2);
            if (a > r_cnt) {
                int extra = (int)(a - r_cnt);
                root = joinFix(root, newNode(b, extra));
            }
            r_cnt = (int)max<ll>(a, r_cnt);
            Rec rec; rec.a = (int)a; rec.b = b; rec.rbefore = rbefore; rec.ty = 1;
            stk.push_back(rec);
        } else if (op[0] == '-') {
            ll a, b; scanf("%lld %lld", &a, &b);
            if (a <= r_cnt) {
                int t1, t2; split(root, (int)(a - 1), t1, t2);
                // in t2: leading blocks with val > b survive and get -b
                push(t2);
                int k; // rows in t2 with val > b
                {
                    int x = t2; int acc = 0;
                    while (x) {
                        push(x);
                        if (lc[x] && mn[lc[x]] <= b) { x = lc[x]; continue; }
                        if (val[x] <= b) { // this block and all after
                            // need rows before this block
                            // acc currently = rows in already-accepted part (left subtrees skipped)
                            // go left to finish
                            // handle: rows with val>b = acc + sz[lc[x]]
                            k = acc + sz[lc[x]];
                            goto done;
                        }
                        acc += sz[lc[x]] + cnt[x];
                        x = rc[x];
                    }
                    k = acc;
                done:;
                }
                int u1, u2; split(t2, k, u1, u2);
                apply(u1, -b);
                root = joinFix(t1, u1);
                r_cnt = sz[root];
            }
            { Rec rec; rec.a = 0; rec.b = 0; rec.rbefore = 0; rec.ty = 0; stk.push_back(rec); }
        } else if (op[0] == 'R') {
            ll u; scanf("%lld", &u);
            while (u-- > 0 && !stk.empty()) {
                Rec rec = stk.back(); stk.pop_back();
                if (rec.ty == 1) {   // undo a '+' : drop created rows, subtract b
                    truncRows(rec.rbefore);
                    r_cnt = rec.rbefore;
                    int take2 = rec.a < r_cnt ? rec.a : r_cnt;
                    int q1, q2; split(root, take2, q1, q2);
                    apply(q1, -rec.b);
                    root = joinFix(q1, q2);
                }
            }
        } else { // '?'
            ll q; scanf("%lld", &q);
            if (r_cnt == 0) { printf("-1 -1\n"); continue; }
            { Rec rec; rec.a = 0; rec.b = 0; rec.rbefore = 0; rec.ty = 0; stk.push_back(rec); }
            blocks.clear();
            enumBlocks(root, blocks);
            ll r = r_cnt;
            ll d = q - 1;
            int nb = (int)blocks.size();
            // X intervals descending: [v+r-rb, v+r-l]
            // Y intervals descending from v_next
            ll l = 1, ansx = -1, ansy = -1;
            int ansI = -1, ansJ = -1;
            ll curStart = 1;
            // build X and Y interval arrays
            static vector<ll> xlo, xhi, ylo, yhi;
            static vector<int> xid, yid;
            xlo.clear(); xhi.clear(); ylo.clear(); yhi.clear(); xid.clear(); yid.clear();
            ll rowStart = 1;
            for (int k = 0; k < nb; k++) {
                ll v = blocks[k].first; ll c = blocks[k].second;
                ll lo = rowStart, hi = rowStart + c - 1;
                xlo.push_back(v + r - hi); xhi.push_back(v + r - lo); xid.push_back(k);
                ll vnext = (k + 1 < nb) ? blocks[k + 1].first : 0;
                ylo.push_back(r - hi + vnext + 1); yhi.push_back(r - hi + v);
                yid.push_back(k);
                rowStart = hi + 1;
            }
            (void)curStart; (void)l;
            int jj = 0, ny = (int)ylo.size();
            for (int i = 0; i < (int)xlo.size() && ansx < 0; i++) {
                ll xa = xlo[i], xb = xhi[i];
                while (jj < ny && ylo[jj] > xb - d) jj++;
                if (jj >= ny) break;
                if (yhi[jj] >= xa - d && ylo[jj] <= xb - d) {
                    ll y = max(ylo[jj], xa - d);
                    ll x = y + d;
                    if (x <= xb && y <= yhi[jj]) {
                        ansx = x; ansy = y; ansI = xid[i]; ansJ = yid[jj];
                    }
                }
            }
            if (ansx < 0) { printf("-1 -1\n"); }
            else {
                ll v = blocks[ansI].first;
                ll i = v + r - ansx;
                ll j = ansy - r + (0);
                // j: from Y interval of block ansJ: y = r - hi' + j, hi' = end row of block ansJ
                ll rs = 1;
                for (int k = 0; k < ansJ; k++) rs += blocks[k].second;
                ll hi2 = rs + blocks[ansJ].second - 1;
                j = ansy - (r - hi2);
                printf("%lld %lld\n", i, j);
            }
        }
    }
    return 0;
}
