#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int MAXL = 1000005;

static char s[MAXL];
static int nxt[MAXL];
static int cnt[MAXL]; /* cnt[i] = |{proper borders of prefix i}| ; cnt[0] = -1 */

static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

/* returns INT_MIN on EOF */
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return INT_MIN;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sign;
}

int main() {
    int T = readInt();
    if (T == INT_MIN || T <= 0) return 0; /* empty input: exit 0, no hang */

    for (int tc = 0; tc < T; tc++) {
        int c = gc();
        while (c != -1 && (c < 'a' || c > 'z')) c = gc();
        int L = 0;
        while (c >= 'a' && c <= 'z') { s[++L] = (char)c; c = gc(); }

        if (L <= 1) { puts("1"); continue; }

        /* KMP next array, 1-indexed */
        nxt[1] = 0;
        int j = 0;
        for (int i = 2; i <= L; i++) {
            while (j && s[j + 1] != s[i]) j = nxt[j];
            if (s[j + 1] == s[i]) j++;
            nxt[i] = j;
        }

        /* border-chain length of every prefix */
        cnt[0] = -1;
        for (int i = 1; i <= L; i++) cnt[i] = cnt[nxt[i]] + 1;

        /* num[i] = number of borders k of prefix i with 2k <= i.
           k = largest border of prefix i with 2k <= i  =>  num[i] = cnt[k] + 1.
           answer = product (num[i] + 1) = product (cnt[k] + 2). */
        long long ans = 1;
        int k = 0;
        for (int i = 2; i <= L; i++) {
            while (k && s[k + 1] != s[i]) k = nxt[k];
            if (s[k + 1] == s[i]) k++;
            while (k * 2 > i) k = nxt[k];
            ans = ans * (long long)(cnt[k] + 2) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
