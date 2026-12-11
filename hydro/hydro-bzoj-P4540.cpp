#include <bits/stdc++.h>
using namespace std;

/* BZOJ 4540 / HNOI2016 Sequence
 * answer(l,r) = sum of the minimum over every contiguous subsegment of a[l..r]
 *
 * pre[i] = previous position whose value is strictly smaller than a[i]
 * nxt[i] = next position whose value is strictly smaller than a[i]
 * fl[i]  = sum_{s=1..i} min(a[s..i])       (all subsegments ending at i)
 * fr[i]  = sum_{t=i..n} min(a[i..t])       (all subsegments starting at i)
 * gl[i]  = fl[1] + ... + fl[i]
 * gr[i]  = fr[i] + ... + fr[n]
 *
 * Let p be the leftmost minimum of a[l..r].  Then
 *   answer = a[p]*(p-l+1)*(r-p+1)            subsegments that contain p
 *          + gr[l]-gr[p]-fr[p]*(p-l)         subsegments inside [l,p-1]
 *          + gl[r]-gl[p]-fl[p]*(r-p)         subsegments inside [p+1,r]
 */

static const int MAXN = 100005;
static const int LOGN = 17;

int n, q;
int a[MAXN];
int pre[MAXN], nxt[MAXN];
long long fl[MAXN], gl[MAXN], fr_[MAXN], gr[MAXN];
int lg2_[MAXN];
int sp[LOGN + 1][MAXN];

/* pick the leftmost position holding the smaller value */
static inline int better(int x, int y) {
    if (a[x] != a[y]) return a[x] < a[y] ? x : y;
    return x < y ? x : y;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    a[0] = INT_MIN;
    a[n + 1] = INT_MIN;

    /* previous strictly smaller */
    int st[MAXN], top = 0;
    st[++top] = 0;
    for (int i = 1; i <= n; i++) {
        while (a[st[top]] >= a[i]) top--;
        pre[i] = st[top];
        st[++top] = i;
    }
    /* next strictly smaller */
    top = 0;
    st[++top] = n + 1;
    for (int i = n; i >= 1; i--) {
        while (a[st[top]] >= a[i]) top--;
        nxt[i] = st[top];
        st[++top] = i;
    }

    for (int i = 1; i <= n; i++)
        fl[i] = fl[pre[i]] + 1LL * a[i] * (i - pre[i]);
    for (int i = 1; i <= n; i++) gl[i] = gl[i - 1] + fl[i];

    for (int i = n; i >= 1; i--)
        fr_[i] = fr_[nxt[i]] + 1LL * a[i] * (nxt[i] - i);
    for (int i = n; i >= 1; i--) gr[i] = gr[i + 1] + fr_[i];

    /* sparse table for range minimum (leftmost on ties) */
    lg2_[1] = 0;
    for (int i = 2; i <= n; i++) lg2_[i] = lg2_[i >> 1] + 1;
    for (int i = 1; i <= n; i++) sp[0][i] = i;
    for (int k = 1; k <= LOGN; k++) {
        int len = 1 << k;
        for (int i = 1; i + len - 1 <= n; i++)
            sp[k][i] = better(sp[k - 1][i], sp[k - 1][i + (len >> 1)]);
    }

    for (int qi = 0; qi < q; qi++) {
        int l, r;
        scanf("%d %d", &l, &r);
        int k = lg2_[r - l + 1];
        int p = better(sp[k][l], sp[k][r - (1 << k) + 1]);
        __int128 res = (__int128)a[p] * (p - l + 1) * (r - p + 1)
                     + ((__int128)gr[l] - gr[p] - (__int128)fr_[p] * (p - l))
                     + ((__int128)gl[r] - gl[p] - (__int128)fl[p] * (r - p));
        printf("%lld\n", (long long)res);
    }
    return 0;
}
