#include <bits/stdc++.h>
using namespace std;

// GCPC11E - Magical Crafting
// Recipe X -> Y Z with d diamonds; default X -> 'x' costs 1.
// Need the minimum number of diamonds to obtain a given lighting sequence
// from stone 'A'  =>  minimum-cost parse of a CFG (interval DP by span).

static const long long INF = (long long)4e18;

int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    for (int tc = 1; tc <= C; tc++) {
        int R, L;
        scanf("%d %d", &R, &L);
        vector<int> rX, rY, rZ;
        vector<long long> rC;
        for (int i = 0; i < R; i++) {
            char a[8], b[8], c[8];
            long long d;
            scanf("%s %s %s %lld", a, b, c, &d);
            rX.push_back(a[0] - 'A');
            rY.push_back(b[0] - 'A');
            rZ.push_back(c[0] - 'A');
            rC.push_back(d);
        }
        // reachable nonterminals from 'A'
        bool reach[26] = {false};
        reach[0] = true;
        for (int it = 0; it < 26; it++)
            for (int r = 0; r < R; r++)
                if (reach[rX[r]]) reach[rY[r]] = reach[rZ[r]] = true;
        vector<int> ids;
        int id[26];
        for (int x = 0; x < 26; x++) {
            id[x] = -1;
            if (reach[x]) { id[x] = (int)ids.size(); ids.push_back(x); }
        }
        int M = (int)ids.size();
        struct Eff { int ix, iy, iz; long long d; };
        vector<Eff> eff;
        for (int r = 0; r < R; r++) {
            if (id[rX[r]] < 0 || id[rY[r]] < 0 || id[rZ[r]] < 0) continue;
            eff.push_back(Eff{id[rX[r]], id[rY[r]], id[rZ[r]], rC[r]});
        }
        printf("CASE #%d\n", tc);
        char s[512];
        for (int q = 0; q < L; q++) {
            int ln;
            scanf("%d %s", &ln, s);
            int len = (int)strlen(s);
            if (len <= 0) { printf("IMPOSSIBLE\n"); continue; }
            size_t stride = (size_t)(len + 1) * (len + 1) * M;
            vector<long long> dp(stride, INF);
            vector<int> cnt((size_t)(len + 1) * (len + 1), 0);
            // precompute for each (span, x): can x derive exactly span terminals? not needed,
            // but skip recipes whose children lengths are below their minimum.
            for (int span = 1; span <= len; span++) {
                for (int i = 0; i + span - 1 < len; i++) {
                    int j = i + span - 1;
                    long long *cell = &dp[((size_t)i * (len + 1) + j) * M];
                    int finite = 0;
                    if (span == 1) {
                        for (int ix = 0; ix < M; ix++)
                            if (ids[ix] + 'a' == s[i]) { cell[ix] = 1; finite++; }
                    } else {
                        for (int k = i; k < j; k++) {
                            if (!cnt[(size_t)i * (len + 1) + k]) continue;
                            if (!cnt[(size_t)(k + 1) * (len + 1) + j]) continue;
                            const long long *Lc = &dp[((size_t)i * (len + 1) + k) * M];
                            const long long *Rc = &dp[((size_t)(k + 1) * (len + 1) + j) * M];
                            for (size_t r = 0; r < eff.size(); r++) {
                                int ix = eff[r].ix, iy = eff[r].iy, iz = eff[r].iz;
                                long long a = Lc[iy];
                                if (a >= INF) continue;
                                long long b = Rc[iz];
                                if (b >= INF) continue;
                                long long v = eff[r].d + a + b;
                                if (v < cell[ix]) cell[ix] = v;
                            }
                        }
                        for (int ix = 0; ix < M; ix++)
                            if (cell[ix] < INF) finite++;
                    }
                    cnt[(size_t)i * (len + 1) + j] = finite;
                }
            }
            long long ans = dp[((size_t)0 * (len + 1) + (len - 1)) * M + id[0]];
            if (ans >= INF) printf("IMPOSSIBLE\n");
            else printf("POSSIBLE WITH %lld DIAMONDS\n", ans);
        }
    }
    return 0;
}
