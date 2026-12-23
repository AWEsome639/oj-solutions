#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
const int MAXN = 1000;
int fact[MAXN + 1], invfact[MAXN + 1], invNum[MAXN + 1];
static const int BUFSIZE = 1 << 20;
static char inbuf[BUFSIZE], outbuf[BUFSIZE];
static int inPos = 0, inLen = 0, outPos = 0;
inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inbuf, 1, BUFSIZE, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inbuf[inPos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
inline void flushOut() {
    if (outPos) { fwrite(outbuf, 1, outPos, stdout); outPos = 0; }
}
inline void writeInt(int x) {
    char tmp[16];
    int l = 0;
    if (x == 0) tmp[l++] = '0';
    else { while (x) { tmp[l++] = char('0' + x % 10); x /= 10; } }
    while (l) outbuf[outPos++] = tmp[--l];
    outbuf[outPos++] = '\n';
    if (outPos > BUFSIZE - 20) flushOut();
}
int modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return (int)r;
}
inline int C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (long long)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}
int main() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
    invfact[MAXN] = modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) invfact[i - 1] = (long long)invfact[i] * i % MOD;
    for (int i = 1; i <= MAXN; ++i) invNum[i] = (long long)fact[i - 1] * invfact[i] % MOD;
    int T = readInt();
    if (T <= 0) return 0;
    while (T--) {
        int N = readInt(), K = readInt();
        int ans = (long long)C(N, K) * C(N, K - 1) % MOD * invNum[N] % MOD;
        writeInt(ans);
    }
    flushOut();
    return 0;
}
