// LOJ 10050 "The XOR Largest Pair" (ybt 2.3 example 2)
// Pick two of the N integers so that their XOR is as large as possible,
// output that maximum. Limits: N <= 1e5, 0 <= A_i < 2^31.
// Method: 0/1 binary trie over bits 30..0. For each element query the trie
// built from earlier elements (indices stay distinct), take the opposite bit
// whenever that subtree exists, then insert the element. Answer < 2^31.
// Node table is sized from the real N (at most 31*N+1 nodes), no clamping.
#include <cstdio>
#include <cstring>
#include <vector>

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readUInt(unsigned int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    unsigned int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10u + (unsigned int)(c - '0');
        c = gc();
    }
    x = v;
    return true;
}

int main() {
    unsigned int nU = 0;
    if (!readUInt(nU)) return 0;
    int n = (int)nU;
    if (n <= 0) {  // no pair can be chosen
        printf("0\n");
        return 0;
    }

    std::vector<unsigned int> a((size_t)n);
    for (int i = 0; i < n; i++) readUInt(a[(size_t)i]);

    // Node 0 is the null node, node 1 is the root: a zero child means "none".
    size_t cap = (size_t)31 * (size_t)n + 2;
    std::vector<int> ch0(cap, 0), ch1(cap, 0);
    int cnt = 1;

    unsigned int best = 0;
    for (int i = 0; i < n; i++) {
        unsigned int v = a[(size_t)i];
        if (i > 0) {
            int p = 1;
            unsigned int cur = 0;
            for (int b = 30; b >= 0; b--) {
                int bit = (int)((v >> b) & 1u);
                int want = bit ^ 1;
                int nxt = want ? ch1[(size_t)p] : ch0[(size_t)p];
                if (nxt) {
                    cur |= (1u << b);
                    p = nxt;
                } else {
                    // Opposite subtree is empty, so every number in this
                    // subtree shares v's bit here: the same-bit child exists.
                    nxt = bit ? ch1[(size_t)p] : ch0[(size_t)p];
                    p = nxt;
                }
            }
            if (cur > best) best = cur;
        }
        int p = 1;
        for (int b = 30; b >= 0; b--) {
            int bit = (int)((v >> b) & 1u);
            int nxt = bit ? ch1[(size_t)p] : ch0[(size_t)p];
            if (!nxt) {
                nxt = ++cnt;
                if (bit) ch1[(size_t)p] = nxt;
                else ch0[(size_t)p] = nxt;
            }
            p = nxt;
        }
    }
    printf("%u\n", best);
    return 0;
}
