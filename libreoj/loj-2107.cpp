/*
 * LibreOJ #2107 "JLOI2015" Castle Attack (cheng chi gong zhan)
 *
 * There are n cities forming a rooted tree (city 1 is the root, f_i < i).
 * City i has defense h_i. City i (i >= 2) also has a transform:
 *   a_i = 0: after conquering i, knight attack += v_i
 *   a_i = 1: after conquering i, knight attack *= v_i   (v_i > 0)
 * A knight with attack x may conquer city i iff x >= h_i; otherwise it dies
 * at i. Each of the m knights starts at city c_i with attack s_i and walks
 * toward the root. Output: for every city the number of knights that died
 * there, then for every knight the number of cities it conquered.
 *
 * ---------------------------------------------------------------------
 * Answer formula.
 * Let dep[1] = 0 and dep[i] = dep[f_i] + 1, so dep[v] is the number of
 * edges from v to the root. The cities on the path from c to the root are
 * c = p_0, p_1, ..., p_dep[c] = 1, exactly dep[c] + 1 cities.
 * If a knight dies at city d = p_k (k = dep[c] - dep[d]), it conquered
 * exactly p_0 .. p_{k-1}, the cities strictly below d on its path, i.e.
 * dep[c] - dep[d] cities. If it survives and conquers the root too, it
 * conquered all dep[c] + 1 cities on the path.
 * Both formulas are also valid at the endpoints (start = root, death at
 * root), giving 1 and 0 respectively.
 *
 * ---------------------------------------------------------------------
 * Algorithm: leftist heaps with lazy affine tags, processed bottom-up.
 *
 * Since f_i < i, process cities i = n, n-1, ..., 1. When city i is
 * processed, heap[i] contains exactly the knights that have conquered every
 * city on their path from their start up to (but not including) i. All
 * descendants j > i have already been processed and their surviving knights
 * merged into their parent's heap.
 *
 * At city i:
 *   1. while the minimum attack in heap[i] is < h_i, that knight dies at i:
 *      pop it, record deathCity[knight] = i, increment dieCount[i].
 *   2. if i > 1, apply city i's transform to the whole heap and merge it
 *      into heap[f_i]. City 1 has no transform.
 *
 * A leftist heap supports merge and extract-min in O(log size) and
 * "apply an affine map x -> x*mul + add to every element" in O(1). Each
 * heap node stores
 * its current value and the tag (mul, add) that must still be applied to
 * its children. Composition: applying x -> x*m + a after a pending
 * x -> x*mu + nu gives x -> x*(mu*m) + (nu*m + a).
 *
 * Overflow handling (important).
 * The statement guarantees every attack value stays in [-1e18, 1e18], but
 * a *tag* may still overflow 64 bits. Example: all knights in a heap have
 * value 5, an additive city makes them all 0, and then a long chain of
 * multiplier-1e18 cities keeps them 0. The composed multiplier is
 * 1e18^(chain length), far beyond 64 bits, while every real value is 0.
 * We therefore store (mul, add) as unsigned 64-bit integers and let all tag
 * arithmetic wrap modulo 2^64. This is well defined (unsigned overflow is
 * not UB) and exact for every value that can actually occur:
 *   - The map x -> (x*mul + add) mod 2^64 agrees with the true integer map
 *     modulo 2^64.
 *   - Whenever a tag is applied to a stored value, the true result is a
 *     real attack value, hence in [-1e18, 1e18] by the guarantee; reducing
 *     it modulo 2^64 and reading it back as signed 64-bit recovers it
 *     exactly on the two's-complement targets used by the judge.
 *   - A new knight is merged in only after merge() pushes the pending tags
 *     of the roots it visits, so a fresh value never inherits a stale tag.
 * No clamp is used anywhere.
 *
 * Complexity: O((n + m) log(n + m)) time and O(n + m) memory.
 * The tree itself is never stored as adjacency lists: every city is merged
 * into its parent exactly once.
 *
 * Constraint coverage (judgeInfo.subtasks = null, so no partial-score
 * subtask table exists; the full limits are the only target):
 *   n, m <= 300000        -> arrays are sized 300005; the merge recursion
 *                            depth is the leftist right spine, O(log n).
 *   h, v, s up to 1e18    -> signed 64-bit values, unsigned 64-bit tags.
 *   f_i < i               -> bottom-up order is a valid topological order.
 *   v_i > 0 when a_i = 1  -> the transform is monotone; lazy composition
 *                            order (new after old) is as coded.
 */
#include <cstdio>
#include <cstring>

typedef long long ll;
typedef unsigned long long ull;

static const int MAXN = 300005;

static int n, m;
static ll h[MAXN];
static int par[MAXN];
static int op[MAXN];
static ll vv[MAXN];
static int dep[MAXN];
static int dieCount[MAXN];
static int startCity[MAXN];
static int deathCity[MAXN];
static int cityHeap[MAXN];

struct HNode {
    ll val;         /* current value (all tags on this node already applied) */
    ull mul, add;   /* pending map x -> x*mul + add for the children */
    int l, r, dis;  /* leftist heap: left, right, null-path length */
};

static HNode hp[MAXN];   /* one node per knight; hp[0] is the null node */

/* Apply the affine map x -> x*mu + ad to the whole heap rooted at x. */
static inline void applyTag(int x, ull mu, ull ad) {
    if (x == 0) return;
    hp[x].val = (ll)((ull)hp[x].val * mu + ad);
    hp[x].mul = hp[x].mul * mu;
    hp[x].add = hp[x].add * mu + ad;
}

/* Push x's pending tag to its children; afterwards x's tag is identity. */
static inline void push(int x) {
    ull mu = hp[x].mul, ad = hp[x].add;
    if (mu != 1ULL || ad != 0ULL) {
        applyTag(hp[x].l, mu, ad);
        applyTag(hp[x].r, mu, ad);
        hp[x].mul = 1ULL;
        hp[x].add = 0ULL;
    }
}

static int mergeHeap(int x, int y) {
    if (x == 0) return y;
    if (y == 0) return x;
    if (hp[x].val > hp[y].val) {
        int t = x; x = y; y = t;
    }
    push(x);
    hp[x].r = mergeHeap(hp[x].r, y);
    if (hp[hp[x].l].dis < hp[hp[x].r].dis) {
        int t = hp[x].l; hp[x].l = hp[x].r; hp[x].r = t;
    }
    hp[x].dis = hp[hp[x].r].dis + 1;
    return x;
}

/* ---------------- fast input ---------------- */
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int readByte() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static ll readInt() {
    int c = readByte();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return 0;
        c = readByte();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = readByte(); }
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readByte();
    }
    return sgn * x;
}

/* ---------------- fast output ---------------- */
static char obuf[1 << 20];
static int opos = 0;

static inline void writeByte(char c) {
    if (opos == (int)sizeof(obuf)) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
    obuf[opos++] = c;
}

static void writeInt(ll x) {
    if (x < 0) { writeByte('-'); x = -x; }
    char t[24];
    int k = 0;
    if (x == 0) t[k++] = '0';
    while (x > 0) { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (k > 0) writeByte(t[--k]);
    writeByte('\n');
}

int main() {
    n = (int)readInt();
    m = (int)readInt();
    if (n <= 0 || m <= 0) return 0;

    for (int i = 1; i <= n; i++) h[i] = readInt();

    dep[1] = 0;
    for (int i = 2; i <= n; i++) {
        par[i] = (int)readInt();
        op[i] = (int)readInt();
        vv[i] = readInt();
        dep[i] = dep[par[i]] + 1;
    }

    /* Knight k becomes heap node k. Insert one by one into its start city. */
    for (int k = 1; k <= m; k++) {
        hp[k].val = readInt();
        startCity[k] = (int)readInt();
        hp[k].mul = 1ULL;
        hp[k].add = 0ULL;
        hp[k].l = 0;
        hp[k].r = 0;
        hp[k].dis = 1;
        cityHeap[startCity[k]] = mergeHeap(cityHeap[startCity[k]], k);
    }

    /* Bottom-up: f_i < i, so children are done before their parent. */
    for (int i = n; i >= 1; i--) {
        int root = cityHeap[i];

        /* Knights with attack < h_i die here. The heap minimum is the root. */
        while (root != 0 && hp[root].val < h[i]) {
            dieCount[i]++;
            deathCity[root] = i;
            push(root);
            root = mergeHeap(hp[root].l, hp[root].r);
        }
        cityHeap[i] = root;

        if (i > 1 && root != 0) {
            if (op[i] == 1) applyTag(root, (ull)vv[i], 0ULL);
            else            applyTag(root, 1ULL, (ull)vv[i]);
            cityHeap[par[i]] = mergeHeap(cityHeap[par[i]], root);
            cityHeap[i] = 0;
        }
    }

    for (int i = 1; i <= n; i++) writeInt(dieCount[i]);

    for (int k = 1; k <= m; k++) {
        ll ans;
        if (deathCity[k] == 0) ans = (ll)dep[startCity[k]] + 1;
        else ans = (ll)dep[startCity[k]] - (ll)dep[deathCity[k]];
        writeInt(ans);
    }

    if (opos > 0) fwrite(obuf, 1, opos, stdout);
    return 0;
}
