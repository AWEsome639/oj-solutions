#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
using namespace std;

static const int HASH_LIMIT = 864;
static const int BJUMP = 110;
static const int MAXK = 12000;

/* variable-bit packed parents: node i uses bitlen(i-1) bits, direct parent value */
static uint64_t PW[264900];
static int prefBit[22], startBit[22];
static uint8_t hb[1024];
static uint32_t ka[MAXK + 5], kdist[MAXK + 5];
static uint16_t ktop[MAXK + 5], kdep[MAXK + 5], kjump[MAXK + 5];

static inline int bitlen(int x){ return (x>=1024)?(10+hb[x>>10]):hb[x]; }
static inline unsigned getfield(int x) {
    if (x <= 1) return 0;
    int k = bitlen(x - 1);
    unsigned pos = (unsigned)(prefBit[k] + (x - startBit[k]) * k);
    unsigned w = pos >> 6, sh = pos & 63;
    uint64_t v = PW[w] >> sh;
    uint64_t hi = PW[w + 1] << ((64 - sh) & 63);
    v |= hi & (0ULL - (uint64_t)(sh != 0));
    return (unsigned)(v & ((1u << k) - 1u));
}
static inline void setfield(int i, unsigned val) {
    int k = bitlen(i - 1);
    unsigned pos = (unsigned)(prefBit[k] + (i - startBit[k]) * k);
    unsigned w = pos >> 6, sh = pos & 63;
    if (sh + k <= 64) {
        uint64_t mask = ((1ULL << k) - 1ULL) << sh;
        PW[w] = (PW[w] & ~mask) | ((uint64_t)val << sh);
    } else {
        unsigned lo = 64 - sh, hi = k - lo;
        uint64_t maskLo = ((1ULL << lo) - 1ULL) << sh;
        PW[w] = (PW[w] & ~maskLo) | ((uint64_t)val << sh);
        uint64_t maskHi = (1ULL << hi) - 1ULL;
        PW[w + 1] = (PW[w + 1] & ~maskHi) | ((uint64_t)val >> lo);
    }
}
static inline bool isKey(int x) {
    if (x == 1) return true;
    uint32_t z = (uint32_t)x;
    z ^= z >> 16;
    z *= 0x7feb352du;
    z ^= z >> 15;
    z *= 0x846ca68bu;
    z ^= z >> 16;
    return (z & 0xFFFFu) < 864u;   /* about 1/76 nodes are keys */
}

static unsigned char inbuf[1 << 12];
static int inpos = 0, inlen = 0;
static inline int readInt() {
    int c;
    for (;;) {
        if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen <= 0) return 0; }
        c = inbuf[inpos++];
        if (c > ' ') break;
    }
    int x = c - '0';
    for (;;) {
        if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen <= 0) return x; }
        c = inbuf[inpos++];
        if (c <= ' ') break;
        x = x * 10 + (c - '0');
    }
    return x;
}
static char outbuf[1 << 12];
static int outlen = 0;
static inline void writeInt(int x) {
    if (outlen > (1 << 12) - 16) { fwrite(outbuf, 1, outlen, stdout); outlen = 0; }
    char tmp[12]; int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf[outlen++] = tmp[--t];
    outbuf[outlen++] = '\n';
}

int main() {
    hb[0] = 0;
    for (int i = 1; i < 1024; i++) hb[i] = (uint8_t)((i >= 2) ? hb[i >> 1] + 1 : 1);
    int pref = 0;
    for (int k = 1; k <= 21; k++) {
        prefBit[k] = pref;
        startBit[k] = (1 << (k - 1)) + 1;
        pref += (1 << (k - 1)) * k;
    }
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    for (int i = 2; i <= n; i++) {
        int p = readInt();
        setfield(i, (unsigned)p);
    }
    int cnt = 0;
    for (int i = 1; i <= n; i++) if (isKey(i)) ka[++cnt] = (uint32_t)i;
    ktop[1] = 1; kdep[1] = 0; kdist[1] = 0;
    for (int i = 2; i <= cnt; i++) {
        int node = (int)ka[i];
        int v = (int)getfield(node);
        unsigned d = 1;
        while (!isKey(v)) { v = (int)getfield(v); d++; }
        int lo = 1, hi = cnt;
        while (lo < hi) { int mid = (lo + hi) >> 1; if (ka[mid] < (uint32_t)v) lo = mid + 1; else hi = mid; }
        ktop[i] = (uint16_t)lo;
        kdep[i] = (uint16_t)(kdep[lo] + 1);
        kdist[i] = d;
    }
    for (int i = 1; i <= cnt; i++) {
        int c = i;
        for (int j = 0; j < BJUMP && c != 1; j++) c = ktop[c];
        kjump[i] = (uint16_t)c;
    }
    for (int qi = 0; qi < m; qi++) {
        int x = readInt(), y = readInt();
        int dx0 = 0, dy0 = 0;
        int kx = x;
        while (!isKey(kx)) { kx = (int)getfield(kx); dx0++; }
        int ky = y;
        while (!isKey(ky)) { ky = (int)getfield(ky); dy0++; }
        int u, v;
        { int lo = 1, hi = cnt; while (lo < hi) { int mid = (lo + hi) >> 1; if (ka[mid] < (uint32_t)kx) lo = mid + 1; else hi = mid; } u = lo; }
        { int lo = 1, hi = cnt; while (lo < hi) { int mid = (lo + hi) >> 1; if (ka[mid] < (uint32_t)ky) lo = mid + 1; else hi = mid; } v = lo; }
        int a1 = u, b1 = v;
        if (kdep[a1] < kdep[b1]) { int tmp = a1; a1 = b1; b1 = tmp; }
        int diff = kdep[a1] - kdep[b1];
        while (diff >= BJUMP) { a1 = kjump[a1]; diff -= BJUMP; }
        while (diff > 0) { a1 = ktop[a1]; diff--; }
        if (a1 != b1) {
            while (kjump[a1] != kjump[b1]) { a1 = kjump[a1]; b1 = kjump[b1]; }
            while (a1 != b1) { a1 = ktop[a1]; b1 = ktop[b1]; }
        }
        int w = a1;
        int dw = kdep[w];
        int nx, ny;
        unsigned dx, dy;
        if (u == w) { nx = x; dx = (unsigned)dx0; }
        else {
            int c = u;
            int dd = kdep[c] - (dw + 1);
            while (dd >= BJUMP) { c = kjump[c]; dd -= BJUMP; }
            while (dd > 0) { c = ktop[c]; dd--; }
            nx = (int)ka[c];
            dx = kdist[c];
        }
        if (v == w) { ny = y; dy = (unsigned)dy0; }
        else {
            int c = v;
            int dd = kdep[c] - (dw + 1);
            while (dd >= BJUMP) { c = kjump[c]; dd -= BJUMP; }
            while (dd > 0) { c = ktop[c]; dd--; }
            ny = (int)ka[c];
            dy = kdist[c];
        }
        if (dy > dx) { int tmp = nx; nx = ny; ny = tmp; unsigned tu = dx; dx = dy; dy = tu; }
        while (dx > dy) { nx = (int)getfield(nx); dx--; }
        while (nx != ny) { nx = (int)getfield(nx); ny = (int)getfield(ny); }
        writeInt(nx);
    }
    if (outlen) fwrite(outbuf, 1, outlen, stdout);
    return 0;
}
