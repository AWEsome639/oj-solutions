#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll INF = (ll)1e18;

int n;
vector<ll> a;
ll cur[2505][2][2], nxt[2505][2][2];

int main() {
    scanf("%d", &n);
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    for (int j = 0; j <= n; j++)
        for (int x = 0; x < 2; x++)
            for (int y = 0; y < 2; y++)
                cur[j][x][y] = INF;

    cur[0][0][0] = 0;
    if (n >= 1) cur[1][0][1] = 0;

    for (int i = 1; i < n; i++) {
        for (int j = 0; j <= n; j++)
            for (int x = 0; x < 2; x++)
                for (int y = 0; y < 2; y++)
                    nxt[j][x][y] = INF;
        for (int j = 0; j <= n; j++) {
            for (int x = 0; x < 2; x++) {
                for (int y = 0; y < 2; y++) {
                    if (cur[j][x][y] >= INF) continue;
                    for (int z = 0; z < 2; z++) {
                        if (y == 1 && z == 1) continue;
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
                        int nj = j + z;
                        if (nj <= n)
                            nxt[nj][y][z] = min(nxt[nj][y][z], cur[j][x][y] + cc);
                    }
                }
            }
        }
        memcpy(cur, nxt, sizeof(cur));
    }

    int maxK = (n + 1) / 2;
    vector<ll> ans(maxK + 1, INF);
    for (int j = 1; j <= maxK; j++) {
        for (int x = 0; x < 2; x++) {
            for (int y = 0; y < 2; y++) {
                if (cur[j][x][y] >= INF) continue;
                ll cc;
                if (y == 1) cc = 0;
                else cc = x ? max(0LL, a[n] - a[n - 1] + 1) : 0;
                ans[j] = min(ans[j], cur[j][x][y] + cc);
            }
        }
    }
    for (int j = 1; j <= maxK; j++) printf("%lld%c", ans[j], j == maxK ? '\n' : ' ');
    return 0;
}
// Time: O(n^2), Memory: O(n)
