#include <bits/stdc++.h>
using namespace std;

typedef long long lint;
const int mod = 1000000007;
const int N = 500010, LOG = 20;

int ans[N];

struct SA {
    int n, r;
    int t1[N << 1], t2[N << 1], cnt[N], sa[N], rk[N], h[N];
    int a[N << 1], Log[N], f[N][LOG];

    int cmp(int *a, int x, int y, int l) {
        return a[x] == a[y] && a[x + l] == a[y + l];
    }

    void getSA(char *s, int _n, int m, int _r) {
        int *x = t1, *y = t2;
        n = _n; r = _r;
        memset(t1, 0, sizeof(int) * (n * 2 + 1));
        memset(t2, 0, sizeof(int) * (n * 2 + 1));
        memset(a, 0, sizeof(int) * (n * 2 + 1));
        for (int i = 1; i <= m; i++) cnt[i] = 0;
        sa[0] = x[0] = a[0] = 0;
        for (int i = 1; i <= n; i++) cnt[x[i] = a[i] = s[i] - 'a' + 1]++;
        for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
        for (int i = n; i; i--) sa[cnt[x[i]]--] = i;
        for (int j = 1, p = 0; p <= n; j <<= 1, m = p) {
            p = 0;
            for (int i = n - j + 1; i <= n; i++) y[++p] = i;
            for (int i = 1; i <= n; i++) if (sa[i] > j) y[++p] = sa[i] - j;
            for (int i = 1; i <= m; i++) cnt[i] = 0;
            for (int i = 1; i <= n; i++) cnt[x[y[i]]]++;
            for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
            for (int i = n; i; i--) sa[cnt[x[y[i]]]--] = y[i];
            swap(x, y);
            for (int i = (p = 1); i <= n; i++)
                x[sa[i]] = (cmp(y, sa[i - 1], sa[i], j) ? p - 1 : p++);
        }
        for (int i = 1; i <= n; i++) rk[sa[i]] = i;
        for (int i = 1, j, p = 0; i <= n; h[rk[i++]] = p)
            for ((p ? p-- : 0), j = sa[rk[i] - 1];
                 max(i, j) + p <= n && a[i + p] == a[j + p]; p++);
        for (int i = 2; i <= n; i++) f[i][0] = h[i];
        for (int i = 2; i <= n; i++) Log[i] = Log[i >> 1] + 1;
        for (int j = 1; (1 << j) <= n; j++)
            for (int i = 2; i + (1 << j) - 1 <= n; i++)
                f[i][j] = min(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
    }

    int operator()(int x, int y) {
        if (r) { x = n - x + 1; y = n - y + 1; }
        if (x == y) return n - x + 1;
        x = rk[x]; y = rk[y];
        if (x > y) swap(x, y);
        x++;
        int k = Log[y - x + 1];
        return min(f[x][k], f[y - (1 << k) + 1][k]);
    }
} lcp, lcs;

namespace UPDATE_space {
    lint b[N][3];
    int n;
    void update(int L, int R, int a2, int a1, lint a0) {
        if (L > R || R > n) return;
        R++;
        lint *bL = b[L], *bR = b[R];
        bL[0] += a0; bL[1] += a1; bL[2] += a2;
        bR[0] -= a0; bR[1] -= a1; bR[2] -= a2;
    }
    int fast_pow(int x, int k, int ans = 1) {
        for (; k; k >>= 1, x = (lint)x * x % mod)
            if (k & 1) ans = (lint)ans * x % mod;
        return ans;
    }
    int getans(int *ans, int n) {
        lint v2 = 0, v1 = 0, v0 = 0;
        for (int i = 1; i <= n; i++) {
            v2 += b[i][2]; v1 += b[i][1]; v0 += b[i][0];
            ans[i] = (ans[i - 1] + (lint)i * i * v2 + (lint)i * v1 + v0) % mod;
        }
        int inv2 = fast_pow(2, mod - 2);
        for (int i = 1; i <= n; i++) ans[i] = (lint)ans[i] * inv2 % mod;
        return 0;
    }
}
using UPDATE_space::update;

char s[N];

void solve(int n, int l) {
    for (int i = 2; i <= n / l; i++) {
        int p = (i * l + 1 <= n) ? lcp((i - 1) * l + 1, i * l + 1) : 0;
        int ss = lcs((i - 1) * l, i * l);
        int L = max((i + 1) * l - ss, i * l);
        int R = min(i * l + p, (i + 1) * l - 1);
        int k = i * l + p;
        if (L > R) continue;
        update(L + 1, min(R + 1, k), 1, 2 * (l - L) + 1, (2LL * l - L + 1) * (-L));
        update(R + 2, k, 0, 2 * (R - L + 1), (R - L + 1LL) * (2 * l - L - R));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> (s + 1);
    int n = strlen(s + 1);
    UPDATE_space::n = n;
    lcp.getSA(s, n, 30, 0);
    reverse(s + 1, s + n + 1);
    lcs.getSA(s, n, 30, 1);
    reverse(s + 1, s + n + 1);
    for (int i = 1; i <= n / 2; i++) solve(n, i);
    UPDATE_space::getans(ans, n);
    for (int i = 1; i <= n; i++) cout << ans[i] << '\n';
    return 0;
}
