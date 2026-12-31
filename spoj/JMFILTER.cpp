#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1200005;
static int par[MAXN], cnt[MAXN], idmap[100005];

static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return ibuf[ipos++];
}
static inline bool readInt(int &out, int &c) {
    while (c >= 0 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    if (c < 0) return false;
    int r = 0; bool any = false;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); any = true; }
    out = r;
    return any;
}

int main() {
    int c = gc();
    int tot = 0;
    int sets = 0;
    string out;
    out.reserve(1 << 16);
    char buf[64];
    int caseNo = 0;
    while (true) {
        int N, M;
        if (!readInt(N, c)) break;
        if (!readInt(M, c)) break;
        if (N == 0 && M == 0) break;
        tot = N; sets = N;
        for (int i = 0; i < N; i++) { par[i] = i; cnt[i] = 1; idmap[i] = i; }
        for (int i = 0; i < M; i++) {
            while (c >= 0 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
            int ch = c; c = gc();
            int x, y;
            if (ch == 'M') {
                readInt(x, c); readInt(y, c);
                int a = find(idmap[x]), b = find(idmap[y]);
                if (a != b) {
                    if (cnt[a] < cnt[b]) swap(a, b);
                    par[b] = a; cnt[a] += cnt[b]; sets--;
                }
            } else {
                readInt(x, c);
                int a = find(idmap[x]);
                if (cnt[a] > 1) { cnt[a]--; sets++; }
                idmap[x] = tot;
                par[tot] = tot; cnt[tot] = 1; tot++;
            }
        }
        caseNo++;
        int len = snprintf(buf, sizeof(buf), "Case #%d: %d\n", caseNo, sets);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
