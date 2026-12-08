// 【APIO2014】Beads and wires  (UOJ #105)
// Standard IO (no grader.h in attachment) -> main required.
//
// Model: every blue edge is created by exactly one Insert operation, and the
// bead created by that Insert "owns" exactly the two blue edges it produced.
// So: colour a subset of edges blue and assign each blue edge to one endpoint
// (its owner) such that every vertex owns 0 or 2 incident blue edges.
// Rooting the final tree at the first bead r: r is never Insert-created (it
// simply exists), so r owns 0 blue edges; every other vertex owns either 0 or
// exactly {edge to parent} + {exactly one edge to a child}.
// The first bead is not given, so we take the maximum over all roots r --
// this is the part a fixed-root DP gets wrong (sample 2: root 1 -> 83, 4 -> 140).
//
// DP (all directions, rerooting):
//   F(u,p): max score of the component on u's side when edge (u,p) is red,
//           u has no ownership slot used.
//   H(u,p): edge (u,p) is blue and OWNED BY u (its weight is included here);
//           then u must also own exactly one child edge.
//   F(u,p) = sum_{c != p} max(F(c,u), H(c,u))
//   H(u,p) = w(u,p) + F(u,p) + max_{c != p} ( w(u,c) + F(c,u) - max(F(c,u),H(c,u)) )
//   answer(r) = sum_{c} max(F(c,r), H(c,r))     -- r owns nothing
//   answer    = max over r of answer(r)
// O(n) time, iterative (no recursion: chain of 200000 would overflow the stack).

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll NEG = -(1LL << 60);

// ---- explicit fast input (avoids slow scanf on 200000 lines) ----
static char *g_buf = NULL;
static size_t g_pos = 0, g_len = 0;

static inline int gc() {
    if (g_pos == g_len) {
        size_t cap = 1 << 16;
        char *tmp = (char *)realloc(g_buf, cap);
        if (!tmp) return EOF;
        g_buf = tmp;
        g_len = fread(g_buf, 1, cap, stdin);
        g_pos = 0;
        if (g_len == 0) return EOF;
    }
    return (unsigned char)g_buf[g_pos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long val = 0;
    while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = gc(); }
    out = (int)(neg ? -val : val);
    return true;
}

int main() {
    int n = 0;
    if (!readInt(n)) return 0;
    if (n <= 1) { printf("0\n"); return 0; }

    const int m = n - 1;
    std::vector<int> head(n + 1, -1);
    std::vector<int> to(2 * m), nxt(2 * m), wt(2 * m);
    int ec = 0;
    for (int i = 0; i < m; ++i) {
        int a = 0, b = 0, c = 0;
        if (!readInt(a)) break;
        readInt(b); readInt(c);
        to[ec] = b; wt[ec] = c; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; wt[ec] = c; nxt[ec] = head[b]; head[b] = ec++;
    }

    // ---- iterative DFS from 1: parent order (parent strictly before child) ----
    std::vector<int> par(n + 1, 0), parw(n + 1, 0), order;
    order.reserve(n);
    std::vector<char> vis(n + 1, 0);
    std::vector<int> stk;
    stk.reserve(n);
    stk.push_back(1);
    vis[1] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                vis[v] = 1;
                par[v] = u;
                parw[v] = wt[e];
                stk.push_back(v);
            }
        }
    }

    std::vector<ll> dnF(n + 1, 0), dnH(n + 1, NEG);   // towards parent
    std::vector<ll> upF(n + 1, NEG), upH(n + 1, NEG); // F(par,u), H(par,u)

    // ---- pass 1: post-order (downwards) ----
    for (int i = (int)order.size() - 1; i >= 1; --i) {
        int u = order[i];
        ll s = 0, best = NEG;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            ll a = std::max(dnF[v], dnH[v]);
            s += a;
            ll g = (ll)wt[e] + dnF[v] - a;
            if (g > best) best = g;
        }
        dnF[u] = s;
        dnH[u] = (best == NEG) ? NEG : ((ll)parw[u] + s + best);
    }

    // ---- pass 2: pre-order (reroot, "all neighbours except one" aggregation) ----
    ll ans = 0;
    for (int idx = 0; idx < (int)order.size(); ++idx) {
        int u = order[idx];
        ll S = 0;
        ll g1 = NEG, g2 = NEG;
        int e1 = -1;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            ll Fv = (v == par[u]) ? upF[u] : dnF[v];
            ll Hv = (v == par[u]) ? upH[u] : dnH[v];
            ll a = std::max(Fv, Hv);
            S += a;
            ll g = (ll)wt[e] + Fv - a;
            if (g > g1) { g2 = g1; g1 = g; e1 = e; }
            else if (g > g2) { g2 = g; }
        }
        if (S > ans) ans = S; // u as the first bead: it owns nothing

        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            ll a = std::max(dnF[v], dnH[v]);
            ll Fuc = S - a;
            ll bg = (e == e1) ? g2 : g1;
            upF[v] = Fuc;
            upH[v] = (bg == NEG) ? NEG : ((ll)wt[e] + Fuc + bg);
        }
    }

    printf("%lld\n", ans);
    return 0;
}
