#pragma GCC optimize("O3","unroll-loops")
#ifdef __x86_64__
#pragma GCC target("popcnt")
#endif
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
template <typename T>
inline void read(T &x) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    T v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
}
static char obuf[1 << 20];
static size_t opos = 0;
static inline void writeChar(char c) {
    obuf[opos++] = c;
    if (opos >= sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
template <typename T>
static inline void write(T x) {
    if (x < 0) { writeChar('-'); x = -x; }
    if (x > 9) write(x / 10);
    writeChar((char)('0' + x % 10));
}
static inline void do_flush() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }

struct P { int coord; int sid; };
static const unsigned long long SID_OFF = 1ULL << 21;

int main() {
    int n, m;
    read(n); read(m);
    vector<vector<int> > vec(n);
    vector<int> du(n, 0);
    for (int v = 1; v < n; v++) {
        int u; read(u); --u;
        vec[u].push_back(v);
        du[v]++;
    }
    for (int i = 0; i < m; i++) {
        int u, v; read(u); read(v); --u; --v;
        vec[u].push_back(v);
        du[v]++;
    }
    // topological order
    vector<int> topo(n), que(n);
    int qh = 0, qt = 0;
    for (int i = 0; i < n; i++) if (!du[i]) que[qt++] = i;
    while (qh < qt) {
        int u = que[qh++];
        topo[qh - 1] = u;
        for (size_t z = 0; z < vec[u].size(); z++) {
            int v = vec[u][z];
            if (!--du[v]) que[qt++] = v;
        }
    }
    int T;
    read(T);
    vector<int> ql(T), qr(T);
    for (int i = 0; i < T; i++) {
        int l, r; read(l); read(r);
        ql[i] = l - 1; qr[i] = r - 1;
    }
    int nBlocks = (n >> 6) + 1;
    vector<int> cnt1(nBlocks + 2, 0), cnt2(nBlocks + 2, 0), cnt3(nBlocks + 2, 0);
    auto countTerm = [&](int R, int H) {
        if (R >= 64) cnt1[(R >> 6) - 1]++;
        if (H >= 64) cnt2[(H >> 6) - 1]++;
        cnt3[R >> 6]++;
    };
    for (int i = 0; i < T; i++) {
        int u = ql[i], v = qr[i];
        countTerm(v, v);
        if (u > 0) { countTerm(u - 1, u - 1); countTerm(u - 1, v); countTerm(v, u - 1); }
    }
    vector<long long> off1(nBlocks + 1, 0), off2(nBlocks + 1, 0), off3(nBlocks + 1, 0);
    for (int b = 0; b < nBlocks; b++) {
        off1[b + 1] = off1[b] + cnt1[b];
        off2[b + 1] = off2[b] + cnt2[b];
        off3[b + 1] = off3[b] + cnt3[b];
    }
    vector<P> a1(off1[nBlocks]), a2(off2[nBlocks]);
    vector<unsigned long long> a3(off3[nBlocks]);
    vector<long long> w1 = off1, w2 = off2, w3 = off3;
    auto addTerm = [&](int R, int H, int sid) {
        if (R >= 64) {
            int b = (R >> 6) - 1;
            a1[w1[b]++] = P{H, sid};
        }
        if (H >= 64) {
            int b = (H >> 6) - 1;
            a2[w2[b]++] = P{R, sid};
        }
        int b = R >> 6;
        unsigned long long key = ((unsigned long long)H << 29) | ((unsigned long long)(R - ((R >> 6) << 6) + 1) << 22) | ((unsigned long long)sid + SID_OFF);
        a3[w3[b]++] = key;
    };
    for (int i = 0; i < T; i++) {
        int u = ql[i], v = qr[i];
        int id = i + 1;
        addTerm(v, v, id);
        if (u > 0) {
            addTerm(u - 1, u - 1, id);
            addTerm(u - 1, v, -id);
            addTerm(v, u - 1, -id);
        }
    }
    // free query arrays
    vector<int>().swap(ql);
    vector<int>().swap(qr);

    int fn = n + 64;
    vector<ull> f(fn), f2(fn);
    vector<long long> ans(T + 1, 0);
    vector<long long> p(n + 64, 0), p2(n + 64, 0), val(n + 64, 0), nval(n + 64, 0);
    for (int cur = 0; cur < nBlocks; cur++) {
        int L = cur << 6, R = L + 63;
        memset(f.data(), 0, sizeof(ull) * fn);
        memset(f2.data(), 0, sizeof(ull) * fn);
        for (int i = L; i <= R; i++) {
            unsigned long long bit = 1ULL << (i - L);
            f[i] |= bit;
            f2[i] |= bit;
        }
        for (int i = n; i >= 1; i--) {
            int u = topo[i - 1];
            const vector<int>& vu = vec[u];
            ull acc = f[u];
            for (size_t z = 0; z < vu.size(); z++) acc |= f[vu[z]];
            f[u] = acc;
        }
        for (int i = 1; i <= n; i++) {
            int u = topo[i - 1];
            ull f2u = f2[u];
            const vector<int>& vu = vec[u];
            for (size_t z = 0; z < vu.size(); z++) f2[vu[z]] |= f2u;
        }
        for (int i = 0; i < n; i++) {
            val[i] = __builtin_popcountll(f[i]);
            nval[i] = __builtin_popcountll(f2[i]);
        }
        for (int i = 1; i < n; i++) {
            if ((i >> 6) == ((i - 1) >> 6)) nval[i] += nval[i - 1];
            val[i] += val[i - 1];
        }
        for (int i = 0; i < n; i++) {
            p[i] += val[i];
            p2[i] += nval[i];
        }
        for (long long z = off1[cur]; z < off1[cur + 1]; z++) {
            int y = a1[z].coord, sid = a1[z].sid;
            if (sid >= 1) ans[sid] += p[y]; else ans[-sid] -= p[y];
        }
        for (long long z = off2[cur]; z < off2[cur + 1]; z++) {
            int x = a2[z].coord, sid = a2[z].sid;
            if (sid >= 1) ans[sid] += p2[x]; else ans[-sid] -= p2[x];
        }
        for (long long z = off3[cur]; z < off3[cur + 1]; z++) {
            unsigned long long key = a3[z];
            int sid = (int)((long long)(key & ((1ULL << 22) - 1)) - (long long)SID_OFF);
            int off = (int)((key >> 22) & 127ULL);
            int h = (int)(key >> 29);
            ull pre = (off == 64) ? ~0ULL : ((1ULL << off) - 1ULL);
            int start = (h >> 6) << 6;
            long long cnt = 0;
            for (int i = start; i <= h; i++) cnt += __builtin_popcountll(pre & f[i]);
            if (sid >= 1) ans[sid] += cnt; else ans[-sid] -= cnt;
        }
    }
    for (int i = 1; i <= T; i++) { write(ans[i]); writeChar('\n'); }
    do_flush();
    return 0;
}
