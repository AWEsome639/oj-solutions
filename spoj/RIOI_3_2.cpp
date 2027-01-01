#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int MAXM = 100000;
static const int MAXN = 20;

static int dp[MAXN + 1][MAXM + 1];
static int pref[MAXN + 1][MAXM + 1];

// fast io
static char ibuf[1 << 16], obuf[1 << 16];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline void writeInt(int v) {
    if (opos > (1 << 16) - 24) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    char tmp[16]; int n = 0;
    if (v == 0) tmp[n++] = '0';
    while (v > 0) { tmp[n++] = char('0' + v % 10); v /= 10; }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

int main() {
    // dp[n][s] = number of partitions of s with parts of size at most n (unordered, repetitions allowed)
    dp[0][0] = 1;
    for (int n = 1; n <= MAXN; n++) {
        for (int s = 0; s <= MAXM; s++) {
            long long v = dp[n - 1][s];
            if (s >= n) v += dp[n][s - n];
            dp[n][s] = (int)(v % MOD);
        }
    }
    for (int n = 0; n <= MAXN; n++) {
        long long acc = 0;
        for (int s = 0; s <= MAXM; s++) {
            acc += dp[n][s];
            if (acc >= MOD) acc -= MOD;
            pref[n][s] = (int)acc;
        }
    }

    int t = readInt();
    while (t--) {
        int N = readInt(), M = readInt();
        long long L = (long long)N * (N + 1) / 2; // minimum sum of N distinct positive ints
        if (M < L) { writeInt(0); continue; }
        int S = (int)(M - L);
        writeInt(pref[N][S]);
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
