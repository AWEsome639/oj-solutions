#include <bits/stdc++.h>
using namespace std;
static int N;
static uint64_t adjB[135][3];
static int bestClique;
struct BS { uint64_t w[3]; };
static inline bool nonEmpty(const BS &b) { return b.w[0] || b.w[1] || b.w[2]; }
static inline void clearBit(BS &b, int v) { b.w[v >> 6] &= ~(1ULL << (v & 63)); }
static inline int firstBit(const BS &b) {
    if (b.w[0]) return __builtin_ctzll(b.w[0]);
    if (b.w[1]) return 64 + __builtin_ctzll(b.w[1]);
    return 128 + __builtin_ctzll(b.w[2]);
}
static void expand(BS P, int size) {
    if (!nonEmpty(P)) { if (size > bestClique) bestClique = size; return; }
    int order[135], color[135], cnt = 0;
    BS uncolored = P;
    int c = 0;
    while (nonEmpty(uncolored)) {
        ++c;
        BS avail = uncolored;
        while (nonEmpty(avail)) {
            int v = firstBit(avail);
            order[cnt] = v; color[cnt] = c; ++cnt;
            clearBit(uncolored, v);
            clearBit(avail, v);
            avail.w[0] &= ~adjB[v][0];
            avail.w[1] &= ~adjB[v][1];
            avail.w[2] &= ~adjB[v][2];
        }
    }
    for (int i = cnt - 1; i >= 0; --i) {
        if (size + color[i] <= bestClique) return;
        int v = order[i];
        BS newP;
        newP.w[0] = P.w[0] & adjB[v][0];
        newP.w[1] = P.w[1] & adjB[v][1];
        newP.w[2] = P.w[2] & adjB[v][2];
        if (!nonEmpty(newP)) { if (size + 1 > bestClique) bestClique = size + 1; }
        else expand(newP, size + 1);
        clearBit(P, v);
    }
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        scanf("%d", &N);
        memset(adjB, 0, sizeof(adjB));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                int x;
                scanf("%d", &x);
                if (x && i != j) adjB[i][j >> 6] |= 1ULL << (j & 63);
            }
        }
        bestClique = 0;
        BS P;
        memset(&P, 0, sizeof(P));
        for (int i = 0; i < N; ++i) P.w[i >> 6] |= 1ULL << (i & 63);
        expand(P, 0);
        out += to_string(bestClique);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
