#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef unsigned int uint;

static unsigned char pc16[1 << 16];

static void initPc() {
    pc16[0] = 0;
    for (int i = 1; i < (1 << 16); ++i)
        pc16[i] = (unsigned char)(pc16[i >> 1] + (i & 1));
}

static inline int pop32(uint x) {
    return (int)pc16[x & 0xffffu] + (int)pc16[(x >> 16) & 0xffffu];
}

static inline int ctz64(ull x) {
    int c = 0;
    if (!(x & 0xffffffffULL)) { x >>= 32; c += 32; }
    if (!(x & 0xffffULL)) { x >>= 16; c += 16; }
    if (!(x & 0xffULL)) { x >>= 8; c += 8; }
    if (!(x & 0xfULL)) { x >>= 4; c += 4; }
    if (!(x & 0x3ULL)) { x >>= 2; c += 2; }
    if (!(x & 0x1ULL)) c += 1;
    return c;
}

int A, B, M;
vector<uint> a, b;
vector<int> oddB, evenB, locOdd, locEven;
int no, ne, Wo, We;
vector<ull> adjBits;          /* no * We : conflict edges odd -> even */
vector<ull> aOdd, aEven;      /* A * Wo, A * We : A-B friendship */

vector<int> matchE, uMatched;
vector<ull> matchedE, visE;

static bool dfsAug(int u, const ull* candE) {
    const ull* au = adjBits.data() + (size_t)u * We;
    for (int w = 0; w < We; ++w) {
        while (true) {
            ull bits = au[w] & candE[w] & ~visE[w];
            if (!bits) break;
            int bb = ctz64(bits);
            visE[w] |= (1ULL << bb);
            int v = (w << 6) + bb;
            int u2 = matchE[v];
            if (u2 == -1 || dfsAug(u2, candE)) {
                matchE[v] = u;
                return true;
            }
        }
    }
    return false;
}

static int maxMatching(const vector<ull>& candO, const vector<ull>& candE) {
    if (no == 0 || ne == 0) return 0;
    for (int v = 0; v < ne; ++v) matchE[v] = -1;
    for (int w = 0; w < We; ++w) matchedE[w] = 0;
    for (int u = 0; u < no; ++u) uMatched[u] = 0;
    int mat = 0;
    /* greedy initial matching */
    for (int u = 0; u < no; ++u) {
        if (!((candO[u >> 6] >> (u & 63)) & 1ULL)) continue;
        const ull* au = adjBits.data() + (size_t)u * We;
        for (int w = 0; w < We; ++w) {
            ull bits = au[w] & candE[w] & ~matchedE[w];
            if (bits) {
                int bb = ctz64(bits);
                int v = (w << 6) + bb;
                matchE[v] = u;
                matchedE[w] |= (1ULL << bb);
                uMatched[u] = 1;
                ++mat;
                break;
            }
        }
    }
    /* augment unmatched odd vertices */
    for (int u = 0; u < no; ++u) {
        if (!((candO[u >> 6] >> (u & 63)) & 1ULL)) continue;
        if (uMatched[u]) continue;
        for (int w = 0; w < We; ++w) visE[w] = 0;
        if (dfsAug(u, candE.data())) ++mat;
    }
    return mat;
}

int main() {
    if (scanf("%d %d %d", &A, &B, &M) != 3) return 0;
    initPc();
    a.resize(A);
    b.resize(B + 1);
    for (int i = 0; i < A; ++i) scanf("%u", &a[i]);
    for (int i = 1; i <= B; ++i) scanf("%u", &b[i]);

    locOdd.assign(B + 1, -1);
    locEven.assign(B + 1, -1);
    for (int j = 1; j <= B; ++j) {
        if (b[j] & 1u) { locOdd[j] = (int)oddB.size(); oddB.push_back(j); }
        else { locEven[j] = (int)evenB.size(); evenB.push_back(j); }
    }
    no = (int)oddB.size();
    ne = (int)evenB.size();
    Wo = (no + 63) >> 6;
    We = (ne + 63) >> 6;

    aOdd.assign((size_t)A * Wo, 0);
    aEven.assign((size_t)A * We, 0);
    for (int t = 0; t < M; ++t) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x;
        if (b[y] & 1u) {
            int p = locOdd[y];
            aOdd[(size_t)x * Wo + (p >> 6)] |= (1ULL << (p & 63));
        } else {
            int p = locEven[y];
            aEven[(size_t)x * We + (p >> 6)] |= (1ULL << (p & 63));
        }
    }

    /* conflict graph: odd-valued B and even-valued B are enemies iff
       popcount(b[u] | b[v]) is even (they are same-parity? no: opposite value parity) */
    adjBits.assign((size_t)no * We, 0);
    for (int u = 0; u < no; ++u) {
        uint bu = b[oddB[u]];
        ull* row = &adjBits[(size_t)u * We];
        for (int v = 0; v < ne; ++v) {
            if ((pop32(bu | b[evenB[v]]) & 1) == 0)
                row[v >> 6] |= (1ULL << (v & 63));
        }
    }

    vector<ull> allO(Wo, ~0ULL), allE(We, ~0ULL);
    if (Wo > 0 && (no & 63)) allO[Wo - 1] = (1ULL << (no & 63)) - 1;
    if (We > 0 && (ne & 63)) allE[We - 1] = (1ULL << (ne & 63)) - 1;

    matchE.resize(ne);
    uMatched.resize(no);
    matchedE.resize(We);
    visE.resize(We);

    vector<ull> candO(Wo), candE(We);
    int ans = 0;

    /* S empty */
    {
        int cnt = no + ne;
        int val = cnt - maxMatching(allO, allE);
        if (val > ans) ans = val;
    }
    /* S singleton */
    for (int i = 0; i < A; ++i) {
        const ull* ao = aOdd.data() + (size_t)i * Wo;
        const ull* ae = aEven.data() + (size_t)i * We;
        int cnt = 0;
        for (int w = 0; w < Wo; ++w) { candO[w] = ao[w]; ull x = candO[w]; while (x) { x &= x - 1; ++cnt; } }
        for (int w = 0; w < We; ++w) { candE[w] = ae[w]; ull x = candE[w]; while (x) { x &= x - 1; ++cnt; } }
        int val = 1 + cnt - maxMatching(candO, candE);
        if (val > ans) ans = val;
    }
    /* S pair: one odd-valued A, one even-valued A */
    for (int i = 0; i < A; ++i) {
        for (int j = i + 1; j < A; ++j) {
            if ((a[i] & 1u) == (a[j] & 1u)) continue;
            const ull* ao1 = aOdd.data() + (size_t)i * Wo;
            const ull* ao2 = aOdd.data() + (size_t)j * Wo;
            const ull* ae1 = aEven.data() + (size_t)i * We;
            const ull* ae2 = aEven.data() + (size_t)j * We;
            int cnt = 0;
            for (int w = 0; w < Wo; ++w) { candO[w] = ao1[w] & ao2[w]; ull x = candO[w]; while (x) { x &= x - 1; ++cnt; } }
            for (int w = 0; w < We; ++w) { candE[w] = ae1[w] & ae2[w]; ull x = candE[w]; while (x) { x &= x - 1; ++cnt; } }
            int val = 2 + cnt - maxMatching(candO, candE);
            if (val > ans) ans = val;
        }
    }

    printf("%d\n", ans);
    return 0;
}
