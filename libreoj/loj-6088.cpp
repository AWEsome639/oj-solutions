#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static int val[MAXN];
static int head[MAXN], nxt_[MAXN];
static int ans[MAXN];
static int opNode[MAXN];
static int addNode[MAXN];
static int posHist[MAXN], oldVal[MAXN];
static int tails[MAXN];
static int snode[MAXN], sedge[MAXN];

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int readInt() {
    char c;
    for (;;) {
        if (ipos == ilen) {
            ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (!ilen) return 0;
        }
        c = ibuf[ipos++];
        if (c >= '0' && c <= '9') break;
    }
    int x = c - '0';
    for (;;) {
        if (ipos == ilen) {
            ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (!ilen) break;
        }
        c = ibuf[ipos++];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
    }
    return x;
}

int main() {
    int n = readInt();
    for (int i = 0; i <= n; ++i) head[i] = -1;
    int nodes = 0, cur = 0, curDepth = 0;
    for (int i = 0; i < n; ++i) {
        int o = readInt(), x = readInt();
        if (o == 0) {
            ++nodes;
            val[nodes] = x;
            nxt_[nodes] = head[cur];
            head[cur] = nodes;
            ++curDepth;
            addNode[curDepth] = nodes;
            cur = nodes;
            opNode[i] = nodes;
        } else {
            curDepth = x;
            cur = addNode[x];
            opNode[i] = cur;
        }
    }
    // iterative DFS with rollback of patience sorting tails (non-decreasing LIS: upper_bound)
    int tailLen = 0;
    int sp = 0;
    snode[0] = 0;
    sedge[0] = head[0];
    sp = 1;
    while (sp > 0) {
        int idx = sp - 1;
        int e = sedge[idx];
        if (e != -1) {
            sedge[idx] = nxt_[e];
            int v = e;
            int x = val[v];
            // upper_bound(tails[0..tailLen), x)
            int lo = 0, hi = tailLen;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (tails[mid] <= x) lo = mid + 1;
                else hi = mid;
            }
            int pos = lo;
            posHist[v] = pos;
            if (pos == tailLen) {
                oldVal[v] = -1;
                tails[tailLen++] = x;
            } else {
                oldVal[v] = tails[pos];
                tails[pos] = x;
            }
            ans[v] = tailLen;
            snode[sp] = v;
            sedge[sp] = head[v];
            ++sp;
        } else {
            --sp;
            int u = snode[idx];
            if (u != 0) {
                if (oldVal[u] == -1) --tailLen;
                else tails[posHist[u]] = oldVal[u];
            }
        }
    }
    // output in operation order
    static char obuf[1 << 22];
    size_t olen = 0;
    for (int i = 0; i < n; ++i) {
        int x = ans[opNode[i]];
        char tmp[12]; int tl = 0;
        do { tmp[tl++] = char('0' + x % 10); x /= 10; } while (x);
        if (olen + tl + 1 > sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        while (tl) obuf[olen++] = tmp[--tl];
        obuf[olen++] = '\n';
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
