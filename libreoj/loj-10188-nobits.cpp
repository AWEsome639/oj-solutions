// LOJ 10188 「一本通 5.6 练习 1」玩具装箱 (HNOI 2008)
// dp[i] = min_j dp[j] + (P[i]-Q[j])^2, P[i]=S[i]+i, Q[j]=P[j]+1+L
// 斜率优化（单调队列维护下凸壳），__int128 防溢出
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

const int MAXN = 50010;
int N;
ll L;
ll S[MAXN], P[MAXN], Q[MAXN];
lll dp[MAXN];
ll M[MAXN];
lll B[MAXN];
int q[MAXN], head, tail;

// slopes are strictly decreasing; lower hull
static inline bool bad(int a, int b, int c) {
    // intersection(a,b) >= intersection(b,c)  => b useless
    return (lll)(B[b] - B[a]) * (M[b] - M[c]) >= (lll)(B[c] - B[b]) * (M[a] - M[b]);
}

static inline lll eval(int j, ll x) {
    return (lll)M[j] * x + B[j];
}

int main() {
    if (scanf("%d %lld", &N, &L) != 2) return 0;
    for (int i = 1; i <= N; ++i) {
        ll c;
        scanf("%lld", &c);
        S[i] = S[i - 1] + c;
        P[i] = S[i] + i;
    }
    Q[0] = L + 1;
    dp[0] = 0;
    head = tail = 0;
    M[0] = -2 * Q[0];
    B[0] = (lll)Q[0] * Q[0];
    q[tail++] = 0;
    for (int i = 1; i <= N; ++i) {
        int j = i - 1;
        if (j > 0) {
            Q[j] = P[j] + 1 + L;
            M[j] = -2 * Q[j];
            B[j] = dp[j] + (lll)Q[j] * Q[j];
        }
        // add line j, slopes strictly decreasing
        while (tail - head >= 2 && bad(q[tail - 2], q[tail - 1], j)) --tail;
        q[tail++] = j;
        // query at x = P[i] (increasing)
        while (tail - head >= 2 && eval(q[head + 1], P[i]) <= eval(q[head], P[i])) ++head;
        dp[i] = (lll)P[i] * P[i] + eval(q[head], P[i]);
    }
    lll ans = dp[N];
    if (ans == 0) { printf("0\n"); return 0; }
    char buf[64];
    int len = 0;
    while (ans > 0) { buf[len++] = char('0' + (int)(ans % 10)); ans /= 10; }
    while (len > 0) putchar(buf[--len]);
    putchar('\n');
    return 0;
}
