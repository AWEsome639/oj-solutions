#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(x * sgn);
    return true;
}

int main() {
    int n, m;
    if (!readInt(n)) return 0;
    if (!readInt(m)) return 0;

    vector<int> eu(m), ev(m);
    vector<int> head(n + 1, -1), nxt(2 * m, -1), to(2 * m, 0), arcE(2 * m, 0);
    int cntArc = 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        readInt(u); readInt(v);
        eu[i] = u; ev[i] = v;
        to[cntArc] = v; arcE[cntArc] = i; nxt[cntArc] = head[u]; head[u] = cntArc; cntArc++;
        to[cntArc] = u; arcE[cntArc] = i; nxt[cntArc] = head[v]; head[v] = cntArc; cntArc++;
    }

    vector<char> vis(n + 1, 0), visE(m, 0), isTree(m, 0);
    vector<int> par(n + 1, 0), pedge(n + 1, -1), it(head), order;
    order.reserve(n);

    // iterative DFS building the spanning tree
    vector<int> stk;
    stk.reserve(n);
    if (n >= 1) { vis[1] = 1; order.push_back(1); stk.push_back(1); }
    while (!stk.empty()) {
        int u = stk.back();
        int arc = it[u];
        if (arc == -1) { stk.pop_back(); continue; }
        int e = arcE[arc];
        it[u] = nxt[arc];
        if (visE[e]) continue;
        visE[e] = 1;
        int v = to[arc];
        if (!vis[v]) {
            vis[v] = 1;
            par[v] = u;
            pedge[v] = e;
            isTree[e] = 1;
            order.push_back(v);
            stk.push_back(v);
        }
    }

    ull seed = 0x243F6A8885A308D3ULL;
    vector<u128> diff(n + 1, 0);
    vector<u128> eval(m, 0);
    for (int e = 0; e < m; e++) {
        if (isTree[e]) continue;
        seed += 0x9E3779B97F4A7C15ULL;
        ull a = seed;
        a = (a ^ (a >> 30)) * 0xBF58476D1CE4E5B9ULL;
        a = (a ^ (a >> 27)) * 0x94D049BB133111EBULL;
        a = a ^ (a >> 31);
        seed += 0x9E3779B97F4A7C15ULL;
        ull b = seed;
        b = (b ^ (b >> 30)) * 0xBF58476D1CE4E5B9ULL;
        b = (b ^ (b >> 27)) * 0x94D049BB133111EBULL;
        b = b ^ (b >> 31);
        u128 z = ((u128)a << 64) | (u128)b;
        if (z == 0) z = ((u128)1 << 100) | 1;
        eval[e] = z;
        diff[eu[e]] ^= z;
        diff[ev[e]] ^= z;
    }

    for (int i = (int)order.size() - 1; i > 0; i--) {
        int v = order[i];
        int pe = pedge[v];
        eval[pe] = diff[v];
        diff[par[v]] ^= diff[v];
    }

    int q;
    if (!readInt(q)) {
        fflush(stdout);
        return 0;
    }
    int connectedSoFar = 0;
    string outbuf;
    outbuf.reserve((size_t)q * 16 + 16);
    u128 basis[128];
    for (int qi = 0; qi < q; qi++) {
        int k;
        readInt(k);
        memset(basis, 0, sizeof(basis));
        bool dependent = false;
        for (int j = 0; j < k; j++) {
            int c;
            readInt(c);
            c ^= connectedSoFar;
            u128 x = 0;
            if (c >= 1 && c <= m) x = eval[c - 1];
            int b = 127;
            for (; b >= 0; b--) {
                if (((x >> b) & 1) == 0) continue;
                if (basis[b] != 0) x ^= basis[b];
                else break;
            }
            if (b < 0) dependent = true;
            else basis[b] = x;
        }
        if (dependent) {
            outbuf += "Disconnected\n";
        } else {
            outbuf += "Connected\n";
            connectedSoFar++;
        }
        if (outbuf.size() > (1u << 20)) {
            fwrite(outbuf.data(), 1, outbuf.size(), stdout);
            outbuf.clear();
        }
    }
    if (!outbuf.empty()) fwrite(outbuf.data(), 1, outbuf.size(), stdout);
    fflush(stdout);
    return 0;
}
