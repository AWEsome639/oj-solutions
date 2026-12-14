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
static int tot = 1;   // node 0 is the NULL sentinel

static int newNode() {
    ch[tot][0] = ch[tot][1] = 0;
    cnt[tot] = 0;
    return tot++;
}

// insert w, LSB-first
static int ins(int u, int w) {
    if (!u) u = newNode();
    int p = u;
    for (int b = 0; b < BITS; ++b) {
        int d = (w >> b) & 1;
        if (!ch[p][d]) ch[p][d] = newNode();
        p = ch[p][d];
        cnt[p]++;
    }
    return u;
}

static int mg(int u, int v) {
    if (!u) return v;
    if (!v) return u;
    cnt[u] += cnt[v];
    ch[u][0] = mg(ch[u][0], ch[v][0]);
    ch[u][1] = mg(ch[u][1], ch[v][1]);
    return u;
}

// add 1 to every value (LSB-first trie)
static int add1(int u) {
    if (!u) return 0;
    int oldL = ch[u][0], oldR = ch[u][1];
    // bit0 = 0 -> becomes 1 (moves to the right, no carry)
    // bit0 = 1 -> becomes 0 and carries into higher bits (goes left, then +1)
    ch[u][1] = oldL;
    ch[u][0] = oldR ? add1(oldR) : 0;
    return u;
}

// XOR of all values in the trie (LSB-first: level b == bit b)
static int xorWalk(int u, int b) {
    if (!u || b >= BITS) return 0;
    int res = 0;
    int r = ch[u][1];
    if (r && (cnt[r] & 1)) res |= (1 << b);
    res ^= xorWalk(ch[u][0], b + 1);
    res ^= xorWalk(ch[u][1], b + 1);
    return res;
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
            answer += (long long)xorWalk(r, 0);
            if (par[u]) root[par[u]] = mg(root[par[u]], root[u]);
        }
    }
    printf("%lld\n", answer);
    return 0;
}
