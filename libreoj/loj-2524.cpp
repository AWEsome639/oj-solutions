// LibreOJ 2524  "HAOI2018" reverse-color game.
//
// Model: a decision is a subset S of edges.  For every vertex v the parity of
// the number of chosen edges incident to v must be color[v] (1 = black), so
// over GF(2) we must solve A*x = b, where A is the (unsigned) incidence matrix
// of the graph and b is the color vector.
//
// For one connected component with n_c vertices and m_c edges:
//   * rank(A) = n_c - 1  (the all-ones vector is the only left-null vector),
//     so the number of solutions is 2^(m_c - (n_c - 1)) when solvable;
//   * solvability: every left-null vector is constant on the component, hence
//     the sum of b over the component must be even, i.e. the component must
//     contain an even number of black vertices.
// Summing m_c - n_c + 1 over all components:
//   answer = 2^(m - n + c) if every component has even black parity, else 0.
//
// Deleting a vertex v.  Fix a DFS tree and let low[] be the usual lowlink.
// For a non-root v the components of G - v that come from v's component are:
//   * for every DFS child c with low[c] >= tin[v]: the whole subtree(c);
//   * one merged component M = (component minus {v} minus those subtrees);
//     it is connected because every remaining child subtree keeps a back edge
//     to a strict ancestor of v.
// A root has no M: its components after deletion are exactly its child
// subtrees (there are no edges between different child subtrees).
// All resulting components need even black parity; the subtree parity is
// sub[], and parity(M) = parity(component) xor color[v] xor (xor of the
// parities of the separated child subtrees).
//
// If all checks pass, the component count after deletion is
//   root:      kids[v]
//   non-root:  1 + separated(v)
// and the global count is c' = (that) + (c - 1).  The answer is then
//   2^((m - deg(v)) - (n - 1) + c').
//
// Complexity: O(n + m) per test case, O(n + m) memory.

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

namespace io {
const int IN_SZ = 1 << 16;
const int OUT_SZ = 1 << 16;
char inBuf[IN_SZ];
int inLen = 0, inPos = 0;
char outBuf[OUT_SZ];
int outLen = 0;

inline char gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, IN_SZ, stdin);
        inPos = 0;
        if (inLen <= 0) return 0;
    }
    return inBuf[inPos++];
}

inline bool readInt(int &out) {
    char c = gc();
    while (c && c <= ' ') c = gc();
    if (!c) return false;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    out = x;
    return true;
}

inline void flushOut() {
    if (outLen) {
        fwrite(outBuf, 1, outLen, stdout);
        outLen = 0;
    }
}

inline void putChar(char c) {
    if (outLen == OUT_SZ) flushOut();
    outBuf[outLen++] = c;
}

void putInt(long long x) {
    if (x < 0) {
        putChar('-');
        x = -x;
    }
    char tmp[24];
    int k = 0;
    do {
        tmp[k++] = (char)('0' + (int)(x % 10));
        x /= 10;
    } while (x);
    while (k) putChar(tmp[--k]);
}
}  // namespace io

static const int MOD = 1000000007;

int main() {
    const int MAXM = 100005;
    vector<int> pw(MAXM + 1);
    pw[0] = 1;
    for (int i = 1; i <= MAXM; ++i) pw[i] = (int)(2LL * pw[i - 1] % MOD);

    int T;
    if (!io::readInt(T)) return 0;

    vector<int> head, to, nxt, deg;
    vector<char> col;
    vector<int> par, kids, comp, sub, oddKids, it;
    vector<int> tin, low, sepCnt, sepOdd, sepXor;
    vector<int> compParity;
    vector<int> stk, order;

    while (T--) {
        int n, m;
        io::readInt(n);
        io::readInt(m);

        head.assign(n + 1, -1);
        to.assign(2 * m, 0);
        nxt.assign(2 * m, 0);
        deg.assign(n + 1, 0);
        par.assign(n + 1, 0);
        kids.assign(n + 1, 0);
        comp.assign(n + 1, 0);
        sub.assign(n + 1, 0);
        oddKids.assign(n + 1, 0);
        tin.assign(n + 1, 0);
        low.assign(n + 1, 0);
        sepCnt.assign(n + 1, 0);
        sepOdd.assign(n + 1, 0);
        sepXor.assign(n + 1, 0);
        col.assign(n + 1, 0);

        int ec = 0;
        for (int i = 0; i < m; ++i) {
            int u, v;
            io::readInt(u);
            io::readInt(v);
            to[ec] = v;
            nxt[ec] = head[u];
            head[u] = ec++;
            to[ec] = u;
            nxt[ec] = head[v];
            head[v] = ec++;
            ++deg[u];
            ++deg[v];
        }

        {
            char c = io::gc();
            while (c && c <= ' ') c = io::gc();
            for (int i = 1; i <= n; ++i) {
                col[i] = (c == '1') ? 1 : 0;
                c = io::gc();
            }
        }

        it = head;
        compParity.clear();
        compParity.push_back(0);
        order.clear();
        int c = 0;
        int timer = 0;

        for (int s = 1; s <= n; ++s) {
            if (tin[s]) continue;
            ++c;
            ++timer;
            tin[s] = low[s] = timer;
            par[s] = 0;
            comp[s] = c;
            int p = col[s];
            stk.clear();
            stk.push_back(s);
            while (!stk.empty()) {
                int x = stk.back();
                int e = it[x];
                if (e == -1) {
                    stk.pop_back();
                    if (par[x] && low[x] < low[par[x]]) low[par[x]] = low[x];
                    order.push_back(x);
                    continue;
                }
                it[x] = nxt[e];
                int u = to[e];
                if (u == par[x]) continue;
                if (!tin[u]) {
                    par[u] = x;
                    ++kids[x];
                    comp[u] = c;
                    ++timer;
                    tin[u] = low[u] = timer;
                    p ^= col[u];
                    stk.push_back(u);
                } else if (tin[u] < low[x]) {
                    low[x] = tin[u];
                }
            }
            compParity.push_back(p);
        }

        for (int v = 1; v <= n; ++v) sub[v] = col[v];
        for (int i = 0; i < (int)order.size(); ++i) {
            int v = order[i];
            if (par[v]) sub[par[v]] ^= sub[v];
        }
        for (int v = 1; v <= n; ++v) {
            if (!par[v]) continue;
            int p = par[v];
            if (sub[v]) ++oddKids[p];
            if (low[v] >= tin[p]) {
                ++sepCnt[p];
                if (sub[v]) ++sepOdd[p];
                sepXor[p] ^= sub[v];
            }
        }

        int oddComps = 0;
        for (int i = 1; i <= c; ++i)
            if (compParity[i]) ++oddComps;

        if (oddComps)
            io::putInt(0);
        else
            io::putInt(pw[m - n + c]);

        for (int v = 1; v <= n; ++v) {
            io::putChar(' ');
            int cp = compParity[comp[v]];
            if (oddComps - cp != 0) {
                io::putInt(0);
                continue;
            }
            bool ok;
            int parts;
            if (par[v] == 0) {
                // root: after deletion every child subtree is a component
                ok = (oddKids[v] == 0);
                parts = kids[v];
            } else {
                ok = (sepOdd[v] == 0) && (((cp ^ col[v] ^ sepXor[v]) & 1) == 0);
                parts = 1 + sepCnt[v];
            }
            if (!ok) {
                io::putInt(0);
                continue;
            }
            int cp2 = parts + (c - 1);
            long long e = (long long)(m - deg[v]) - (long long)(n - 1) + cp2;
            io::putInt(pw[(int)e]);
        }
        io::putChar('\n');
    }

    io::flushOut();
    return 0;
}
