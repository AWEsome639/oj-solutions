#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool rdInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

static char obuf[1 << 22];
static size_t olen = 0;

static inline void flushOut() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}
static inline void putChar(char c) {
    if (olen == sizeof(obuf)) flushOut();
    obuf[olen++] = c;
}
static inline void putStr(const char *s) {
    for (; *s; ++s) putChar(*s);
}
static inline void putInt(int v) {
    if (v == 0) { putChar('0'); return; }
    char t[12]; int n = 0;
    if (v < 0) { putChar('-'); v = -v; }
    while (v) { t[n++] = char('0' + v % 10); v /= 10; }
    while (n) putChar(t[--n]);
}

int main() {
    int T;
    if (!rdInt(T)) return 0;
    vector<unsigned char> g;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M, K;
        rdInt(N); rdInt(M); rdInt(K);
        if (N <= 0 || M <= 0) continue;
        size_t cells = (size_t)N * (size_t)M;
        g.assign(cells, 0);
        for (int k = 0; k < K; ++k) {
            int r, c;
            if (!rdInt(r)) break;
            rdInt(c);
            if (r < 0 || r >= N || c < 0 || c >= M) continue;
            unsigned char &cur = g[(size_t)r * M + c];
            if (cur == 255) continue; /* duplicate mine */
            cur = 255;
            for (int dr = -1; dr <= 1; ++dr) {
                int nr = r + dr;
                if (nr < 0 || nr >= N) continue;
                for (int dc = -1; dc <= 1; ++dc) {
                    if (!dr && !dc) continue;
                    int nc = c + dc;
                    if (nc < 0 || nc >= M) continue;
                    unsigned char &nb = g[(size_t)nr * M + nc];
                    if (nb != 255) ++nb;
                }
            }
        }
        putStr("Scenario #");
        putInt(tc);
        putChar(':');
        putChar('\n');
        for (int r = 0; r < N; ++r) {
            const unsigned char *row = &g[(size_t)r * M];
            for (int c = 0; c < M; ++c) {
                unsigned char v = row[c];
                if (v == 255) putChar('*');
                else if (v == 0) putChar('-');
                else putChar(char('0' + v));
            }
            putChar('\n');
        }
    }
    flushOut();
    return 0;
}
