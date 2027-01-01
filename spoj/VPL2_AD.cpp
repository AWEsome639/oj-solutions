#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline bool rdInt(int &o) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool n = false; if (c == '-') { n = true; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    o = n ? -v : v; return true;
}
static inline bool isCell(int c) { return c == '-' || c == '*' || (c >= '1' && c <= '8'); }

int main() {
    int T;
    if (!rdInt(T)) return 0;
    vector<char> g;      /* padded board, border = 'X' */
    vector<unsigned char> cov; /* 1 = digit already revealed by an adjacent empty */
    vector<int> stk;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M;
        if (!rdInt(N)) break;
        rdInt(M);
        if (N <= 0 || M <= 0) continue;
        int W = M + 2;
        size_t tot = (size_t)(N + 2) * W;
        g.assign(tot, 'X');
        size_t filled = 0;
        int c = gc();
        while (filled < (size_t)N * M) {
            if (c == -1) break;
            if (isCell(c)) {
                int i = (int)(filled / M), j = (int)(filled % M);
                g[(size_t)(i + 1) * W + (j + 1)] = (char)c;
                ++filled;
            }
            c = gc();
        }
        cov.assign(tot, 0);
        long long clicks = 0;
        /* treat 'X' border as neither empty nor digit; visited marker in g: 'V' */
        for (int i = 1; i <= N; ++i) {
            size_t base = (size_t)i * W;
            for (int j = 1; j <= M; ++j) {
                size_t p = base + j;
                if (g[p] != '-') continue;
                ++clicks;
                g[p] = 'V';
                stk.clear(); stk.push_back((int)p);
                while (!stk.empty()) {
                    int cur = stk.back(); stk.pop_back();
                    int nb[8] = {cur - 1, cur + 1, cur - W, cur + W, cur - W - 1, cur - W + 1, cur + W - 1, cur + W + 1};
                    for (int k = 0; k < 8; ++k) {
                        int q = nb[k];
                        char ch = g[q];
                        if (ch == '-') { g[q] = 'V'; stk.push_back(q); }
                        else if (ch >= '1' && ch <= '8') cov[q] = 1;
                    }
                }
            }
        }
        for (int i = 1; i <= N; ++i) {
            size_t base = (size_t)i * W;
            for (int j = 1; j <= M; ++j) {
                size_t p = base + j;
                char ch = g[p];
                if (ch >= '1' && ch <= '8' && !cov[p]) ++clicks;
            }
        }
        printf("Scenario #%d: %lld\n", tc, clicks);
    }
    return 0;
}
