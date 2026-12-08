// LOJ 507 「LibreOJ NOI Round #1」接竹竿
// dp[i] = max score on prefix i; intervals [j,i] with c_j=c_i removed.
// dp[i] = max(dp[i-1], S[i] + max_{j<i,c_j=c_i}(dp[j-1]-S[j-1]))
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <algorithm>
using namespace std;

static const int BUF = 1 << 25;
static char ibuf[BUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline long long readLL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

int main() {
    int n = (int)readLL();
    int k = (int)readLL();
    if (n <= 0) { printf("0\n"); return 0; }
    int *c = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) c[i] = (int)readLL();
    const long long NEG = LLONG_MIN / 4;
    long long *best = (long long *)malloc(sizeof(long long) * (size_t)(k + 1));
    for (int i = 0; i <= k; i++) best[i] = NEG;
    long long S = 0, f = 0; // f = dp[i-1], S = S[i-1]
    for (int i = 0; i < n; i++) {
        long long v = readLL();
        long long prevF = f, prevS = S;
        S += v;
        // f_i = max(f_{i-1}, S_i + best[c_i])
        if (best[c[i]] != NEG) {
            long long cand = S + best[c[i]];
            if (cand > f) f = cand;
        }
        // update: j = i (1-indexed): dp[j-1] - S[j-1] = prevF - prevS
        if (prevF - prevS > best[c[i]]) best[c[i]] = prevF - prevS;
    }
    printf("%lld\n", f);
    return 0;
}
