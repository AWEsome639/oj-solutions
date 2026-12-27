#include <bits/stdc++.h>
using namespace std;

// 反色刷: maintain parity of black degree per vertex and black-edge count per
// connected component of the full graph. Answer -1 if any odd black degree,
// else number of components containing at least one black edge.

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
static int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == EOF) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { for (int i = 0; i < n; ++i) p[i] = i; }
    int find(int x) {
        int r = x;
        while (p[r] != r) r = p[r];
        while (p[x] != r) { int nx = p[x]; p[x] = r; x = nx; }
        return r;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};

int main() {
    int n = readInt(), m = readInt();
    vector<int> u(m), v(m), col(m);
    DSU dsu(n);
    for (int i = 0; i < m; ++i) {
        u[i] = readInt() - 1;
        v[i] = readInt() - 1;
        col[i] = readInt();
        dsu.unite(u[i], v[i]);
    }
    vector<int> comp(n);
    for (int i = 0; i < n; ++i) comp[i] = dsu.find(i);

    vector<unsigned char> odd(n, 0);
    vector<int> blackCnt(n, 0);
    int oddTotal = 0;
    for (int i = 0; i < m; ++i) {
        if (col[i]) {
            odd[u[i]] ^= 1;
            odd[v[i]] ^= 1;
            blackCnt[comp[u[i]]]++;
        }
    }
    for (int i = 0; i < n; ++i) if (odd[i]) oddTotal++;
    int active = 0;
    for (int i = 0; i < n; ++i) if (comp[i] == i && blackCnt[i] > 0) active++;

    int q = readInt();
    string out;
    out.reserve((size_t)q * 4);
    char tmp[16];
    for (int i = 0; i < q; ++i) {
        int op = readInt();
        if (op == 1) {
            int x = readInt();
            int a = u[x], b = v[x], c = comp[a];
            if (col[x]) {
                col[x] = 0;
                blackCnt[c]--;
                if (blackCnt[c] == 0) active--;
            } else {
                col[x] = 1;
                if (blackCnt[c] == 0) active++;
                blackCnt[c]++;
            }
            if (odd[a]) oddTotal--; else oddTotal++;
            odd[a] ^= 1;
            if (odd[b]) oddTotal--; else oddTotal++;
            odd[b] ^= 1;
        } else {
            if (oddTotal > 0) {
                out += "-1\n";
            } else {
                int len = snprintf(tmp, sizeof(tmp), "%d\n", active);
                out.append(tmp, len);
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
