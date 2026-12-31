#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
typedef long long ll;
static const int MAXN = 1000005;
static ll mArr[MAXN];
static i128 bArr[MAXN];
static char inbuf[1 << 16];
static int inpos = 0, inlen = 0;
static inline int gc() {
    if (inpos == inlen) { inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin); inpos = 0; if (inlen <= 0) return -1; }
    return inbuf[inpos++];
}
static inline ll readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return neg ? -v : v;
}
static char obuf[1 << 16];
static int opos = 0;
static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void outChar(char c) { if (opos == (int)sizeof(obuf)) flushOut(); obuf[opos++] = c; }
static void outInt(i128 v) {
    if (v == 0) { outChar('0'); return; }
    bool neg = false;
    if (v < 0) { neg = true; v = -v; }
    char tmp[64]; int n = 0;
    while (v > 0) { tmp[n++] = (char)('0' + (int)(v % 10)); v /= 10; }
    if (neg) outChar('-');
    while (n > 0) outChar(tmp[--n]);
}
static inline i128 val(int k, ll x) { return (i128)mArr[k] * x + bArr[k]; }
int main() {
    ll T = readInt();
    for (ll tc = 0; tc < T; tc++) {
        ll L = readInt();
        ll N = readInt();
        int head = 0, tail = 0;
        ll P = 0;
        i128 dp = 0;
        mArr[0] = -2 * L;
        bArr[0] = (i128)L * L;
        for (ll i = 0; i < N; i++) {
            P += readInt();
            while (head < tail && val(head, P) >= val(head + 1, P)) head++;
            dp = (i128)P * P + val(head, P);
            ll m = -2 * (P + L);
            i128 b = dp + (i128)(P + L) * (P + L);
            while (tail > head) {
                ll m1 = mArr[tail]; i128 b1 = bArr[tail];
                ll m0 = mArr[tail - 1]; i128 b0 = bArr[tail - 1];
                if ((i128)(b1 - b0) * (m1 - m) >= (i128)(b - b1) * (m0 - m1)) tail--;
                else break;
            }
            ++tail;
            mArr[tail] = m;
            bArr[tail] = b;
        }
        outInt(dp);
        outChar('\n');
    }
    flushOut();
    return 0;
}
