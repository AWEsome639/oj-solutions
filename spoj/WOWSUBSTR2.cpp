// WOWSUBSTR2 - Counting WOW-Substrings2
// Sliding window: lo = 1 + max(previous occurrences of every character seen).
// For each end position i the valid starts are lo..i, so the WOW substrings
// ending at i have lengths 1..(i-lo+1) and contribute L*(L+1)/2.
// Sum modulo 100007 (composite, so no modular division is used).
#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 20];
static int blen = 0, bpos = 0;

static inline int gc() {
    if (bpos >= blen) {
        blen = (int)fread(buf, 1, sizeof(buf), stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return (unsigned char)buf[bpos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

int main() {
    const long long MOD = 100007;
    static int lastSeen[1000005];
    static int stamp[1000005];
    int T = readInt();
    if (T <= 0) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n = readInt(), m = readInt();
        (void)m;
        long long ans = 0;
        int lo = 1;
        for (int i = 1; i <= n; ++i) {
            int v = readInt();
            int prev = (stamp[v] == tc) ? lastSeen[v] : 0;
            if (prev + 1 > lo) lo = prev + 1;
            long long L = i - lo + 1;
            ans += L * (L + 1) / 2;
            if (ans >= MOD) ans %= MOD;
            lastSeen[v] = i;
            stamp[v] = tc;
        }
        printf("Case %d: %lld\n", tc, ans % MOD);
    }
    return 0;
}
