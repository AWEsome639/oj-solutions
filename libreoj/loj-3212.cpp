#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static void print128(lll x) {
    if (x == 0) { putchar('0'); return; }
    char buf[64];
    int p = 0;
    while (x > 0) { buf[p++] = char('0' + (int)(x % 10)); x /= 10; }
    while (p--) putchar(buf[p]);
}

int main() {
    // The judge requires file IO: partition.in / partition.out
    freopen("partition.in", "r", stdin);
    freopen("partition.out", "w", stdout);

    int n, type;
    if (scanf("%d %d", &n, &type) != 2) return 0;

    // Memory budget (n = 4e7): S 320MB + w 320MB + pre 160MB + q 160MB = 960MB (< 1024MB).
    // No __int128 array needed: the greedy decisions only use prefix sums and last-segment
    // lengths; the 128-bit answer is accumulated at the end along the pre[] chain.
    ll *S = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    ll *w = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    int *pre = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *q = (int *)malloc(sizeof(int) * (size_t)(n + 1));

    S[0] = 0; w[0] = 0; pre[0] = 0;

    if (type == 0) {
        for (int i = 1; i <= n; i++) {
            ll v;
            scanf("%lld", &v);
            S[i] = S[i - 1] + v;
        }
    } else {
        ll x, y, z, b1, b2;
        int m;
        scanf("%lld %lld %lld %lld %lld %d", &x, &y, &z, &b1, &b2, &m);
        vector<ll> p(m + 1), lo(m + 1), hi(m + 1);
        for (int i = 1; i <= m; i++) scanf("%lld %lld %lld", &p[i], &lo[i], &hi[i]);
        ll prev2 = b1, prev1 = b2;
        int seg = 1;
        ll curS = 0;
        for (int i = 1; i <= n; i++) {
            ll bi;
            if (i == 1) bi = b1;
            else if (i == 2) bi = b2;
            else {
                bi = (x * prev1 + y * prev2 + z) & ((1LL << 30) - 1);
                prev2 = prev1;
                prev1 = bi;
            }
            while (seg < m && p[seg] < i) seg++;
            ll len = hi[seg] - lo[seg] + 1;
            curS += (bi % len) + lo[seg];
            S[i] = curS;
        }
    }

    // Greedy: pre[i] is the largest j with S[j] + w[j] <= S[i];
    // monotone queue over key[j] = S[j] + w[j].
    int l = 1, r = 0;
    q[0] = 0;
    for (int i = 1; i <= n; i++) {
        ll Si = S[i];
        while (l <= r) {
            int j = q[l];
            if (Si >= S[j] + w[j]) l++;
            else break;
        }
        int j = q[l - 1];
        ll wi = Si - S[j];
        w[i] = wi;
        pre[i] = j;
        ll keyi = Si + wi;
        while (l <= r) {
            int jr = q[r];
            if (keyi <= S[jr] + w[jr]) r--;
            else break;
        }
        q[++r] = i;
    }

    lll ans = 0;
    int cur = n;
    while (cur > 0) {
        ll d = w[cur];
        ans += (lll)d * d;
        cur = pre[cur];
    }
    print128(ans);
    putchar('\n');
    fflush(stdout);
    return 0;
}
// Time: O(n), Memory: ~960MB at n=4e7 (S 320 + w 320 + pre 160 + q 160)
