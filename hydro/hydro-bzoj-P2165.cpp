#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll NEG = LLONG_MIN / 4;
static const int MAXN = 100;
static const int MAXP = 60;
static ll pw[MAXP][MAXN][MAXN];
static ll cur[MAXN], nxt[MAXN];
static ll tmp[MAXN][MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        long long m;
        scanf("%d %lld", &n, &m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                long long w;
                scanf("%lld", &w);
                if (w > 0) {
                    if (w > m) w = m;
                    pw[0][i][j] = w;
                } else if (i == j) {
                    pw[0][i][j] = 0;   /* zero-gain stay: model "at most t rides" */
                } else {
                    pw[0][i][j] = NEG;
                }
            }
        }
        int top = 0;
        for (int p = 1; p < MAXP; p++) {
            for (int i = 0; i < n; i++) {
                ll *ci = tmp[i];
                for (int j = 0; j < n; j++) ci[j] = NEG;
                for (int k = 0; k < n; k++) {
                    ll a = pw[p - 1][i][k];
                    if (a == NEG) continue;
                    const ll *bk = pw[p - 1][k];
                    for (int j = 0; j < n; j++) {
                        ll b = bk[j];
                        if (b == NEG) continue;
                        ll v = a + b;
                        if (v > m) v = m;
                        if (v > ci[j]) ci[j] = v;
                    }
                }
            }
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) pw[p][i][j] = tmp[i][j];
            top = p;
            bool sat = false;
            for (int j = 0; j < n; j++)
                if (pw[p][0][j] >= m) sat = true;
            if (sat) break;
        }
        for (int j = 0; j < n; j++) cur[j] = NEG;
        cur[0] = 0;
        long long ans = 0;
        for (int p = top; p >= 0; p--) {
            for (int j = 0; j < n; j++) nxt[j] = NEG;
            for (int i = 0; i < n; i++) {
                ll a = cur[i];
                if (a == NEG) continue;
                const ll *row = pw[p][i];
                for (int j = 0; j < n; j++) {
                    ll b = row[j];
                    if (b == NEG) continue;
                    ll v = a + b;
                    if (v > m) v = m;
                    if (v > nxt[j]) nxt[j] = v;
                }
            }
            bool below = true;
            for (int j = 0; j < n; j++)
                if (nxt[j] >= m) { below = false; break; }
            if (below) {
                for (int j = 0; j < n; j++) cur[j] = nxt[j];
                ans += (1LL << p);
            }
        }
        printf("%lld\n", ans + 1);
    }
    return 0;
}
