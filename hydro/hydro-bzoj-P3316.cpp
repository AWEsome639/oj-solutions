#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL128;

static const int MAXN = 200005;
static int n, l, r;
static ll a[MAXN];
static ll P[MAXN];
static LL128 T[MAXN];
static int dqm[2][MAXN];
static int dh[2], dt[2];

static ll gcdll(ll x, ll y) {
    while (y) { ll t = x % y; x = y; y = t; }
    return x;
}

static ll rd() {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = getchar();
    if (c == EOF) return LLONG_MIN;
    int s = 1;
    if (c == '-') { s = -1; c = getchar(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar(); }
    return s * v;
}

int main() {
    ll t0 = rd();
    if (t0 == LLONG_MIN) return 0;
    n = (int)t0;
    l = (int)rd();
    r = (int)rd();
    for (int i = 1; i <= n; i++) a[i] = rd();
    for (int i = 1; i <= n; i++) a[i + n] = a[i];
    P[0] = 0;
    for (int i = 1; i <= 2 * n; i++) P[i] = P[i - 1] + a[i];

    int L0 = l;
    if (L0 & 1) L0++;
    int L1 = r;
    if (L1 & 1) L1--;
    if (L0 > L1) { printf("0\n"); return 0; }

    ll Ap = 0, Bp = 1;
    for (int iter = 0; iter < 300; iter++) {
        T[0] = 0;
        for (int i = 1; i <= 2 * n; i++) T[i] = T[i - 1] + (LL128)Bp * a[i] - Ap;
        dh[0] = dh[1] = dt[0] = dt[1] = 0;
        LL128 best = -((LL128)1 << 126);
        int bi = -1, bj = -1;
        for (int i = 0; i <= 2 * n; i++) {
            int j = i - L0;
            if (j >= 0 && j <= n - 1) {
                int p = j & 1;
                while (dt[p] > dh[p] && T[dqm[p][dt[p] - 1]] >= T[j]) dt[p]--;
                dqm[p][dt[p]++] = j;
            }
            int p = i & 1;
            int lim = i - L1;
            while (dh[p] < dt[p] && dqm[p][dh[p]] < lim) dh[p]++;
            if (dh[p] < dt[p]) {
                int jj = dqm[p][dh[p]];
                LL128 cand = T[i] - T[jj];
                if (cand > best) { best = cand; bi = i; bj = jj; }
            }
        }
        if (bi < 0 || best <= 0) break;
        ll A = P[bi] - P[bj];
        ll B = bi - bj;
        if (A == 0) break;
        ll g = gcdll(A, B);
        Ap = A / g;
        Bp = B / g;
    }
    if (Bp == 1) printf("%lld\n", Ap);
    else printf("%lld/%lld\n", Ap, Bp);
    return 0;
}
