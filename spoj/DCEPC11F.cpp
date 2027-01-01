#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAXD = 201;
const int MAXK = 7;

long long cur[MAXD][MAXK][MAXK];
long long nxt[MAXD][MAXK][MAXK];

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        int KP = M - 5;
        int off = N;
        memset(cur, 0, sizeof(cur));
        cur[off][KP][KP] = 1;

        for (int minute = 1; minute <= N; minute++) {
            for (int d = -minute; d <= minute; d++) {
                for (int k1 = 0; k1 <= KP; k1++) {
                    for (int k2 = 0; k2 <= KP; k2++) {
                        nxt[d + off][k1][k2] = 0;
                    }
                }
            }
            for (int d = -(minute - 1); d <= minute - 1; d++) {
                for (int k1 = 0; k1 <= KP; k1++) {
                    for (int k2 = 0; k2 <= KP; k2++) {
                        long long v = cur[d + off][k1][k2];
                        if (v == 0) continue;
                        int i = d + off;
                        long long a;
                        a = nxt[i + 1][k1][k2] + v; if (a >= MOD) a -= MOD; nxt[i + 1][k1][k2] = a;
                        a = nxt[i - 1][k1][k2] + v; if (a >= MOD) a -= MOD; nxt[i - 1][k1][k2] = a;
                        if (k1 > 0) { a = nxt[i][k1 - 1][k2] + v; if (a >= MOD) a -= MOD; nxt[i][k1 - 1][k2] = a; }
                        if (k2 > 0) { a = nxt[i][k1][k2 - 1] + v; if (a >= MOD) a -= MOD; nxt[i][k1][k2 - 1] = a; }
                        a = nxt[i][k1][k2] + v; if (a >= MOD) a -= MOD; nxt[i][k1][k2] = a;
                    }
                }
            }
            memcpy(cur, nxt, sizeof(cur));
        }

        long long ans = 0;
        for (int k1 = 0; k1 <= KP; k1++) {
            for (int k2 = 0; k2 <= KP; k2++) {
                ans += cur[off][k1][k2];
                if (ans >= MOD) ans -= MOD;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
