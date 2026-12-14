#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static void print128(lll x) {
    if (x == 0) { printf("0"); return; }
    string s;
    while (x) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    printf("%s", s.c_str());
}

int main() {
    int n, type;
    scanf("%d %d", &n, &type);

    vector<ll> S(n + 1, 0);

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
        for (int i = 1; i <= n; i++) {
            ll bi;
            if (i == 1) bi = b1;
            else if (i == 2) bi = b2;
            else {
                bi = (x * prev1 + y * prev2 + z) & ((1LL << 30) - 1);
                prev2 = prev1;
                prev1 = bi;
            }
            while (seg <= m && p[seg] < i) seg++;
            ll len = hi[seg] - lo[seg] + 1;
            S[i] = S[i - 1] + (bi % len) + lo[seg];
        }
    }

    vector<lll> f(n + 1, 0);
    vector<ll> w(n + 1, 0);
    vector<int> q(n + 2, 0);

    int l = 1, r = 0;
    q[0] = 0;
    for (int i = 1; i <= n; i++) {
        while (l <= r && S[i] - S[q[l]] >= w[q[l]]) l++;
        int j = q[l - 1];
        w[i] = S[i] - S[j];
        f[i] = f[j] + (lll)w[i] * w[i];
        while (l <= r && S[i] + w[i] <= S[q[r]] + w[q[r]]) r--;
        q[++r] = i;
    }

    print128(f[n]);
    printf("\n");
    return 0;
}
// Time: O(n), Memory: O(n)
