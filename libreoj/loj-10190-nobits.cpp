// LOJ 10190 「一本通 5.6 练习 3」特别行动队 (APIO 2010)
// dp[i] = max_j dp[j] + a*(S[i]-S[j])^2 + b*(S[i]-S[j]) + c
//       = a*S[i]^2 + b*S[i] + c + max_j ( m_j*S[i] + t_j )
// m_j = -2a*S[j] 严格递增，S[i] 递增 -> 单调队列维护上凸壳 O(n)
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
typedef __int128 lll;

static const int MAXN = 1000005;
int n;
ll A, Bc, C;
ll S[MAXN];
ll dp[MAXN];
ll M[MAXN];
ll T[MAXN];
int q[MAXN], head, tail;

static inline bool bad(int x, int y, int z) {
    // 斜率递增、求最大值：y 无用当且仅当 xyz 交点次序反转
    return (lll)(T[y] - T[x]) * (M[y] - M[z]) >= (lll)(T[z] - T[y]) * (M[x] - M[y]);
}

static inline lll eval(int j, ll x) {
    return (lll)M[j] * x + T[j];
}

// 快速读入
static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    scanf("%lld %lld %lld", &A, &Bc, &C);
    long long dummy;
    (void)dummy;
    for (int i = 1; i <= n; ++i) {
        ll x;
        if (!readInt(x)) return 0;
        S[i] = S[i - 1] + x;
    }
    dp[0] = 0;
    M[0] = 0;
    T[0] = 0;
    head = tail = 0;
    q[tail++] = 0;
    for (int i = 1; i <= n; ++i) {
        int j = i - 1;
        if (j > 0) {
            M[j] = -2 * A * S[j];
            T[j] = dp[j] + A * S[j] * S[j] - Bc * S[j];
        }
        while (tail - head >= 2 && bad(q[tail - 2], q[tail - 1], j)) --tail;
        q[tail++] = j;
        while (tail - head >= 2 && eval(q[head + 1], S[i]) >= eval(q[head], S[i])) ++head;
        ll best = (ll)eval(q[head], S[i]);
        dp[i] = A * S[i] * S[i] + Bc * S[i] + C + best;
    }
    printf("%lld\n", dp[n]);
    return 0;
}
