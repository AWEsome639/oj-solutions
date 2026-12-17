#include <bits/stdc++.h>
using namespace std;

int ntype;
int stock0[6];
int Y[6][3];
int y00m[6], y01m[6], y11m[6];
uint8_t y00b[6], y01b[6], y11b[6];
uint16_t vals[16];

inline uint16_t gateOut(int t, uint16_t a, uint16_t b) {
    return (uint16_t)(((~(a | b)) & y00m[t]) | ((a ^ b) & y01m[t]) | ((a & b) & y11m[t]));
}
inline int ctz32(uint32_t x) {
    int b = 0;
    while ((x & 1u) == 0u) { x >>= 1; b++; }
    return b;
}
inline int popcntInt(int x) {
    int c = 0;
    while (x) { x &= x - 1; c++; }
    return c;
}

inline uint8_t gateOut8(int t, uint8_t a, uint8_t b) {
    return (uint8_t)(((uint8_t)(~(a | b)) & y00b[t]) | ((a ^ b) & y01b[t]) | ((a & b) & y11b[t]));
}

int targetBit[65536];
char present[65536];
char seenK[6][65536];
int stockRem[6];

struct Cand {
    uint16_t out;
    uint8_t a, b, k;
};
inline bool keyLess(const Cand &x, const Cand &y) {
    if (x.b != y.b) return x.b < y.b;
    if (x.a != y.a) return x.a < y.a;
    return x.k < y.k;
}
inline bool keyGreater(const Cand &x, const Cand &y) { return keyLess(y, x); }

vector<Cand> cands;   // all canonical candidates for current prefix
vector<Cand> tcands;  // target-producing subset in key order
vector<Cand> path;
vector<uint16_t> targets;
int q, fullMask;
int stockSum;

static uint32_t lowTab[256][256];
static uint32_t highTab[256][256];

inline void tryAddCand(int A, int B, int K, uint16_t out, int *tk, int *to, int &tc) {
    if (present[out]) return;
    if (seenK[K][out]) return;
    seenK[K][out] = 1;
    tk[tc] = K;
    to[tc] = out;
    tc++;
    Cand c; c.out = out; c.a = (uint8_t)A; c.b = (uint8_t)B; c.k = (uint8_t)K;
    cands.push_back(c);
    if (targetBit[out]) tcands.push_back(c);
}

// generate candidates using byte tables (all must produce targets)
void genTargetOnly(int newId, int *tk, int *to, int &tc) {
    uint16_t vn = vals[newId];
    for (int A = 1; A <= newId; A++) {
        uint16_t va = vals[A];
        uint32_t mask = lowTab[va & 255][vn & 255] & highTab[va >> 8][vn >> 8];
        while (mask) {
            int bit = ctz32(mask);
            mask &= mask - 1;
            int K = bit / q + 1;
            int t = bit % q;
            uint16_t out = targets[t];
            if (present[out]) continue;
            if (seenK[K][out]) continue;
            seenK[K][out] = 1;
            tk[tc] = K;
            to[tc] = out;
            tc++;
            Cand c; c.out = out; c.a = (uint8_t)A; c.b = (uint8_t)newId; c.k = (uint8_t)K;
            tcands.push_back(c);
        }
    }
}

void genNormal(int newId, int *tk, int *to, int &tc) {
    uint16_t vn = vals[newId];
    for (int A = 1; A <= newId; A++) {
        uint16_t va = vals[A];
        for (int K = 1; K <= ntype; K++) {
            uint16_t out = gateOut(K, va, vn);
            tryAddCand(A, newId, K, out, tk, to, tc);
        }
    }
}

bool dfsTarget(int depth, int gotMask, int startT);

bool dfsNormal(int depth, int auxLeft, int gotMask, int startPos) {
    if (gotMask == fullMask) return true;
    int missing = q - popcntInt(gotMask);
    if (stockSum - depth < missing) return false;
    int candCount = (int)cands.size();
    for (int idx = startPos; idx < candCount; idx++) {
        Cand c = cands[idx];
        int k = c.k;
        if (stockRem[k] <= 0) continue;
        if (present[c.out]) continue;
        int bit = targetBit[c.out];
        int nGot = gotMask;
        int nAux = auxLeft;
        if (bit) nGot |= bit;
        else nAux--;
        if (nAux < 0) continue;
        path.push_back(c);
        stockRem[k]--;
        present[c.out] = 1;
        int newId = 4 + depth + 1;
        vals[newId] = c.out;
        if (nGot == fullMask) return true;
        size_t savedCand = cands.size();
        size_t savedT = tcands.size();
        int tk[128], to[128]; int tc = 0;
        bool ok = false;
        if (nAux > 0) {
            genNormal(newId, tk, to, tc);
            if (dfsNormal(depth + 1, nAux, nGot, idx + 1)) ok = true;
        } else {
            genTargetOnly(newId, tk, to, tc);
            int tStart = 0;
            while (tStart < (int)tcands.size() && !keyGreater(tcands[tStart], c)) tStart++;
            if (dfsTarget(depth + 1, nGot, tStart)) ok = true;
        }
        if (ok) return true;
        for (int t = 0; t < tc; t++) seenK[tk[t]][to[t]] = 0;
        tcands.resize(savedT);
        cands.resize(savedCand);
        present[c.out] = 0;
        stockRem[k]++;
        path.pop_back();
    }
    return false;
}

bool dfsTarget(int depth, int gotMask, int startT) {
    if (gotMask == fullMask) return true;
    int missing = q - popcntInt(gotMask);
    if (stockSum - depth < missing) return false;
    int tCount = (int)tcands.size();
    for (int j = startT; j < tCount; j++) {
        Cand c = tcands[j];
        int k = c.k;
        if (stockRem[k] <= 0) continue;
        if (present[c.out]) continue;
        int bit = targetBit[c.out];
        if ((gotMask & bit) != 0) continue;
        int nGot = gotMask | bit;
        path.push_back(c);
        stockRem[k]--;
        present[c.out] = 1;
        int newId = 4 + depth + 1;
        vals[newId] = c.out;
        size_t savedT = tcands.size();
        int tk[128], to[128]; int tc = 0;
        if (nGot == fullMask) return true;
        genTargetOnly(newId, tk, to, tc);
        if (dfsTarget(depth + 1, nGot, j + 1)) return true;
        for (int t = 0; t < tc; t++) seenK[tk[t]][to[t]] = 0;
        tcands.resize(savedT);
        present[c.out] = 0;
        stockRem[k]++;
        path.pop_back();
    }
    return false;
}

int main() {
    cands.reserve(1024); tcands.reserve(1024); path.reserve(16);
    if (scanf("%d", &ntype) != 1) return 0;
    stockSum = 0;
    for (int t = 1; t <= ntype; t++) {
        int m, a, b, c;
        scanf("%d %d %d %d", &m, &a, &b, &c);
        stock0[t] = m;
        stockSum += m;
        Y[t][0] = a; Y[t][1] = b; Y[t][2] = c;
        y00m[t] = a ? 0xFFFF : 0;
        y01m[t] = b ? 0xFFFF : 0;
        y11m[t] = c ? 0xFFFF : 0;
        y00b[t] = a ? 0xFF : 0;
        y01b[t] = b ? 0xFF : 0;
        y11b[t] = c ? 0xFF : 0;
    }
    uint16_t inp[5], tgt[5];
    for (int j = 1; j <= 4; j++) { inp[j] = 0; tgt[j] = 0; }
    for (int r = 0; r < 16; r++) {
        for (int j = 1; j <= 4; j++) {
            int x; scanf("%d", &x);
            if (x) inp[j] |= (uint16_t)(1u << r);
        }
        for (int j = 1; j <= 4; j++) {
            int x; scanf("%d", &x);
            if (x) tgt[j] |= (uint16_t)(1u << r);
        }
    }
    memset(targetBit, 0, sizeof(targetBit));
    memset(present, 0, sizeof(present));
    memset(seenK, 0, sizeof(seenK));
    for (int j = 1; j <= 4; j++) {
        uint16_t t = tgt[j];
        bool isInput = false;
        for (int i = 1; i <= 4; i++) if (inp[i] == t) isInput = true;
        if (isInput) continue;
        bool dup = false;
        for (size_t i = 0; i < targets.size(); i++) if (targets[i] == t) dup = true;
        if (!dup) targets.push_back(t);
    }
    q = (int)targets.size();
    fullMask = (1 << q) - 1;
    for (int i = 0; i < q; i++) targetBit[targets[i]] = 1 << i;
    // precompute byte lookup tables
    if (q > 0) {
        for (int x = 0; x < 256; x++)
            for (int y = 0; y < 256; y++) {
                uint32_t lo = 0, hi = 0;
                for (int K = 1; K <= ntype; K++) {
                    uint8_t o8 = gateOut8(K, (uint8_t)x, (uint8_t)y);
                    int base = (K - 1) * q;
                    for (int t = 0; t < q; t++) {
                        if (o8 == (uint8_t)(targets[t] & 255)) lo |= (1u << (base + t));
                        if (o8 == (uint8_t)(targets[t] >> 8)) hi |= (1u << (base + t));
                    }
                }
                lowTab[x][y] = lo;
                highTab[x][y] = hi;
            }
    }
    bool solved = false;
    int hFound = -1;
    if (q == 0) { solved = true; hFound = 0; }
    else if (q <= stockSum) {
        for (int h = 0; h <= stockSum - q; h++) {
            memset(present, 0, sizeof(present));
            memset(seenK, 0, sizeof(seenK));
            for (int i = 1; i <= 4; i++) { vals[i] = inp[i]; present[inp[i]] = 1; }
            for (int t = 1; t <= ntype; t++) stockRem[t] = stock0[t];
            cands.clear(); tcands.clear(); path.clear();
            int tk[128], to[128]; int tc = 0;
            // initial candidates
            for (int B = 1; B <= 4; B++) {
                for (int A = 1; A <= B; A++) {
                    for (int K = 1; K <= ntype; K++) {
                        uint16_t out = gateOut(K, vals[A], vals[B]);
                        tryAddCand(A, B, K, out, tk, to, tc);
                    }
                }
            }
            if (h == 0) {
                if (dfsTarget(0, 0, 0)) { solved = true; hFound = 0; break; }
            } else {
                if (dfsNormal(0, h, 0, 0)) { solved = true; hFound = h; break; }
            }
        }
    }
    if (!solved) { printf("No\n"); return 0; }
    printf("Yes\n");
    printf("%d\n", (int)path.size());
    for (size_t i = 0; i < path.size(); i++) {
        int S = (int)i + 5;
        printf("%d %d %d %d\n", S, (int)path[i].k, (int)path[i].a, (int)path[i].b);
    }
    int outId[5];
    for (int j = 1; j <= 4; j++) {
        int found = -1;
        for (int i = 1; i <= 4; i++) if (inp[i] == tgt[j]) { found = i; break; }
        if (found == -1) {
            for (size_t i = 0; i < path.size(); i++) {
                if (path[i].out == tgt[j]) { found = (int)i + 5; break; }
            }
        }
        outId[j] = found;
    }
    printf("%d %d %d %d\n", outId[1], outId[2], outId[3], outId[4]);
    return 0;
}
