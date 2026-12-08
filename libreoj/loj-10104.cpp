// LOJ #10104 「一本通 3.6 练习 5」Blockade  (canonical: LOJ #5342 / POI2008 Blokada)
// Task: for every vertex u, count ordered pairs (a,b), a!=b, that are reachable
// in the original graph but NOT reachable after deleting u.
// Method: Tarjan cut vertices with subtree sizes.  O(n + m), iterative DFS.
// Works for disconnected graphs: answer for u only depends on u's own component.

#include <cstdio>
#include <cstring>

typedef long long i64;

static const int MAXN = 100005;   // n <= 100000
static const int MAXM = 1000005;  // 2*m, m <= 500000

static int head[MAXN], to[MAXM], nxt[MAXM], ec;
static int dfn[MAXN], low[MAXN], siz[MAXN], it[MAXN], par[MAXN], pare[MAXN], sepSum[MAXN];
static int order[MAXN], stk[MAXN];
static i64 sepPairs[MAXN], ans[MAXN];
static int timer, ocnt;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    int m = readInt();
    if (m < 0) m = 0;

    memset(head, -1, sizeof(head));   // static arrays only, no dynamic allocation
    ec = 0;
    for (int i = 0; i < m; ++i) {
        int a = readInt(), b = readInt();
        if (a < 1 || b < 1 || a > n || b > n || a == b) continue;
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }

    for (int s = 1; s <= n; ++s) {
        if (dfn[s]) continue;
        int start = ocnt;
        dfn[s] = low[s] = ++timer;
        siz[s] = 1;
        par[s] = 0;
        pare[s] = -1;
        it[s] = head[s];
        sepSum[s] = 0;
        sepPairs[s] = 0;
        order[ocnt++] = s;

        int top = 0;
        stk[top++] = s;
        while (top > 0) {
            int u = stk[top - 1];
            int e = it[u];
            if (e == -1) {                      // u finished
                --top;
                int p = par[u];
                if (p) {
                    siz[p] += siz[u];
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] >= dfn[p]) {     // subtree of u splits off when p removed
                        sepSum[p] += siz[u];
                        sepPairs[p] += (i64)siz[u] * (siz[u] - 1);
                    }
                }
                continue;
            }
            it[u] = nxt[e];                     // consume edge
            int v = to[e];
            if (e == (pare[u] ^ 1)) continue;   // skip the exact edge we came in by
            if (!dfn[v]) {                      // tree edge
                dfn[v] = low[v] = ++timer;
                siz[v] = 1;
                par[v] = u;
                pare[v] = e;                    // pair (e, e^1) belongs to the same road
                it[v] = head[v];
                sepSum[v] = 0;
                sepPairs[v] = 0;
                order[ocnt++] = v;
                stk[top++] = v;
            } else if (dfn[v] < low[u]) {       // back edge to an ancestor
                low[u] = dfn[v];
            }
        }

        int c = siz[s];                          // size of this connected component
        i64 total = (i64)c * (c - 1);            // ordered pairs inside the component
        for (int i = start; i < ocnt; ++i) {
            int u = order[i];
            int rest = c - 1 - sepSum[u];        // the part that stays attached upwards
            i64 still = sepPairs[u] + (i64)rest * (rest - 1);
            ans[u] = total - still;              // pairs that become unreachable
        }
    }

    char obuf[1 << 16];
    int opos = 0;
    for (int i = 1; i <= n; ++i) {
        i64 x = ans[i];
        char tmp[24];
        int k = 0;
        if (x == 0) tmp[k++] = '0';
        while (x > 0) {
            tmp[k++] = (char)('0' + (int)(x % 10));
            x /= 10;
        }
        if (opos + k + 1 >= (int)sizeof(obuf)) {
            fwrite(obuf, 1, (size_t)opos, stdout);
            opos = 0;
        }
        while (k > 0) obuf[opos++] = tmp[--k];
        obuf[opos++] = '\n';
    }
    if (opos) fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
