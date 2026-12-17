#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)1e18;
static ll cur[2505][2][2], nxt[2505][2][2];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n + 2);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    int maxK = (n + 1) / 2;
    for (int j = 0; j <= maxK; j++)
        for (int x = 0; x < 2; x++)
            for (int y = 0; y < 2; y++)
                cur[j][x][y] = INF;
    cur[0][0][0] = 0;
    if (n >= 1) cur[1][0][1] = 0;
    for (int i = 1; i < n; i++) {
        int lim = (i + 1) / 2;          // max peaks among positions 1..i
        if (lim > maxK) lim = maxK;
        int nlim = (i + 2) / 2;         // max peaks among positions 1..i+1
        if (nlim > maxK) nlim = maxK;
        for (int j = 0; j <= nlim; j++)
            for (int x = 0; x < 2; x++)
                for (int y = 0; y < 2; y++)
                    nxt[j][x][y] = INF;
        for (int j = 0; j <= lim; j++) {
            for (int x = 0; x < 2; x++) {
                for (int y = 0; y < 2; y++) {
                    if (cur[j][x][y] >= INF) continue;
                    for (int z = 0; z < 2; z++) {
                        if (y == 1 && z == 1) continue;
                        int nj = j + z;
                        if (nj > nlim) continue;
                        ll cc;
                        if (y == 1) {
                            cc = 0;
                        } else {
                            ll L = x ? a[i - 1] : INF;
                            ll R = z ? a[i + 1] : INF;
                            if (L >= INF && R >= INF) cc = 0;
                            else {
                                ll p = min(L, R);
                                cc = max(0LL, a[i] - p + 1);
                            }
                        }
                        if (cur[j][x][y] + cc < nxt[nj][y][z])
                            nxt[nj][y][z] = cur[j][x][y] + cc;
                    }
                }
            }
        }
        for (int j = 0; j <= nlim; j++)
            for (int x = 0; x < 2; x++)
                for (int y = 0; y < 2; y++)
                    cur[j][x][y] = nxt[j][x][y];
        lim = nlim;
    }
    for (int j = 1; j <= maxK; j++) {
        ll ans = INF;
        for (int x = 0; x < 2; x++) {
            for (int y = 0; y < 2; y++) {
                if (cur[j][x][y] >= INF) continue;
                ll cc;
                if (y == 1) cc = 0;
                else cc = x ? max(0LL, a[n] - a[n - 1] + 1) : 0;
                ans = min(ans, cur[j][x][y] + cc);
            }
        }
        printf("%lld%c", ans, j == maxK ? '\n' : ' ');
    }
    return 0;
}
