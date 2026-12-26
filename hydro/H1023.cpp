#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int W = 8;
static const int BITS = W * 64;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static inline char gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    return ibuf[ipos++];
}
static inline int readInt() {
    char c = gc();
    while (c < '0' || c > '9') c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline ull readULL() {
    char c = gc();
    while (c < '0' || c > '9') c = gc();
    ull x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (ull)(c - '0'); c = gc(); }
    return x;
}
static inline int readToken() {
    char c = gc();
    while (c != '!' && c != '&' && c != '|' && c != '^' && (c < '0' || c > '9')) c = gc();
    if (c == '!') return 64;
    if (c == '&') return 65;
    if (c == '|') return 66;
    if (c == '^') return 67;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    vector<int> tok(n);
    for (int i = 0; i < n; i++) tok[i] = readToken();
    int m = readInt();
    vector<ull> b(m);
    for (int i = 0; i < m; i++) b[i] = readULL();
    vector<ull> stk((size_t)n * W);
    string out;
    out.reserve(m);
    ull varMask[64][W];
    for (int s = 0; s < m; s += BITS) {
        int cnt = min(BITS, m - s);
        memset(varMask, 0, sizeof(varMask));
        for (int j = 0; j < cnt; j++) {
            ull v = b[s + j];
            int word = j >> 6;
            ull bit = 1ULL << (j & 63);
            while (v) {
                int bitidx = __builtin_ctzll(v);
                varMask[bitidx][word] |= bit;
                v &= v - 1;
            }
        }
        int top = 0;
        for (int i = 0; i < n; i++) {
            int t = tok[i];
            if (t < 64) {
                ull* dst = &stk[(size_t)top * W];
                for (int w = 0; w < W; w++) dst[w] = varMask[t][w];
                top++;
            } else if (t == 64) {
                ull* dst = &stk[(size_t)(top - 1) * W];
                for (int w = 0; w < W; w++) dst[w] = ~dst[w];
            } else {
                int bpos = top - 1, apos = top - 2;
                ull* A = &stk[(size_t)apos * W];
                ull* B = &stk[(size_t)bpos * W];
                if (t == 65) { for (int w = 0; w < W; w++) A[w] &= B[w]; }
                else if (t == 66) { for (int w = 0; w < W; w++) A[w] |= B[w]; }
                else { for (int w = 0; w < W; w++) A[w] ^= B[w]; }
                top--;
            }
        }
        ull* res = &stk[0];
        for (int j = 0; j < cnt; j++) {
            out.push_back(((res[j >> 6] >> (j & 63)) & 1ULL) ? '1' : '0');
        }
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
