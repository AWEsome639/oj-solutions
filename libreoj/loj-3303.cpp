// LOJ #3303 "Tree" (joint provincial selection 2020 A)
// Rooted at 1; node i has value v_i.  For x let c_1..c_k be the nodes of
// subtree(x) (x included).  val(x) = XOR over c of (v_c + dist(c,x)).
// Print sum over x of val(x).
//
// Let a(c) = v_c + depth(c).  Then val(x) is the XOR of the multiset
//     { a(c) - depth(x) : c in subtree(x) }.
// Process bottom-up with an LSB-first binary trie holding a(c)-depth(u):
//   * merge the children's tries
//   * add 1 to every value  (depth(u)-1 -> depth(u))
//   * insert a(x)-depth(x) = v[x]
//   * val(x) = XOR of everything in the trie
// The trie is LSB-first (root = bit 0) precisely so that "add 1" is the
// classic local operation: at each node swap the two children and carry
// into the branch that used to hold the odd values.
// O(n log V) time and memory.
#include <cstdio>
#include <cstring>

static const int MAXN = 530005;
static const int BITS = 21;
static const int MAXNODE = MAXN * (BITS + 1);

static int ch[MAXNODE][2];
static int cnt[MAXNODE];
static int xr[MAXNODE];    // XOR of (value >> level) over the subtree
static int lvl[MAXNODE];   // bit level of this node (LSB-first)
static int tot = 1;   // node 0 is the NULL sentinel

static int newNode() {
    ch[tot][0] = ch[tot][1] = 0;
    cnt[tot] = 0;
    xr[tot] = 0;
    lvl[tot] = 0;
    return tot++;
}

// insert w, LSB-first
static int ins(int u, int w) {
    if (!u) u = newNode();
    static int path[MAXNODE];
    int p = u, plen = 0;
    path[plen++] = p;
    for (int b = 0; b < BITS; ++b) {
        int d = (w >> b) & 1;
        if (!ch[p][d]) { int nn = newNode(); lvl[nn] = b + 1; ch[p][d] = nn; }
        p = ch[p][d];
        cnt[p]++;
        path[plen++] = p;
    }
    // recompute xr bottom-up
    for (int i = plen - 1; i >= 0; --i) {
        int q = path[i];
        int par = (i > 0) ? path[i - 1] : 0;
        int b = lvl[q] - 1;   // level at which the PARENT decides (for q itself use lvl[q]-1)
        // xr[q] combines its two children at level lvl[q]
        int bq = lvl[q];
        if (bq >= BITS) { xr[q] = 0; continue; }
        int par1 = ch[q][1] ? (cnt[ch[q][1]] & 1) : 0;
        int sub = ((ch[q][0] ? xr[ch[q][0]] : 0) ^ (ch[q][1] ? xr[ch[q][1]] : 0));
        xr[q] = par1 | (sub << 1);
        (void)b; (void)par;
    }
    return u;
}

static int mg(int u, int v) {
    if (!u) return v;
    if (!v) return u;
    cnt[u] += cnt[v];
    ch[u][0] = mg(ch[u][0], ch[v][0]);
    ch[u][1] = mg(ch[u][1], ch[v][1]);
    int bq = lvl[u];
    if (bq < BITS) {
        int par1 = ch[u][1] ? (cnt[ch[u][1]] & 1) : 0;
        int sub = ((ch[u][0] ? xr[ch[u][0]] : 0) ^ (ch[u][1] ? xr[ch[u][1]] : 0));
        xr[u] = par1 | (sub << 1);
    } else xr[u] = 0;
    return u;
}

// add 1 to every value (LSB-first trie)
static int add1(int u) {
    if (!u) return 0;
    int oldL = ch[u][0], oldR = ch[u][1];
    ch[u][1] = oldL;
    ch[u][0] = oldR ? add1(oldR) : 0;
    int bq = lvl[u];
    if (bq < BITS) {
        int par1 = ch[u][1] ? (cnt[ch[u][1]] & 1) : 0;
        int sub = ((ch[u][0] ? xr[ch[u][0]] : 0) ^ (ch[u][1] ? xr[ch[u][1]] : 0));
        xr[u] = par1 | (sub << 1);
    } else xr[u] = 0;
    return u;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static int v[MAXN], par[MAXN], dep[MAXN];
    for (int i = 1; i <= n; ++i) scanf("%d", &v[i]);
    for (int i = 2; i <= n; ++i) scanf("%d", &par[i]);
    par[1] = 0; dep[1] = 0;

    static int root[MAXN], headC[MAXN], nxtC[MAXN];
    for (int i = 1; i <= n; ++i) { root[i] = 0; headC[i] = 0; }
    for (int i = 2; i <= n; ++i) { nxtC[i] = headC[par[i]]; headC[par[i]] = i; }

    static int stack[MAXN], state[MAXN];
    long long answer = 0;
    int sp = 0;
    stack[sp] = 1; state[sp] = 0; ++sp;
    while (sp > 0) {
        int u = stack[sp - 1];
        if (state[sp - 1] == 0) {
            state[sp - 1] = 1;
            for (int c = headC[u]; c; c = nxtC[c]) {
                dep[c] = dep[u] + 1;
                stack[sp] = c; state[sp] = 0; ++sp;
            }
        } else {
            --sp;
            int r = root[u];
            if (r) r = add1(r);
            r = ins(r, v[u]);
            root[u] = r;
            answer += (long long)xr[r];
            if (par[u]) root[par[u]] = mg(root[par[u]], root[u]);
        }
    }
    printf("%lld\n", answer);
    return 0;
}
