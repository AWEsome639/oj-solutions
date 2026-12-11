#include <bits/stdc++.h>
using namespace std;

/* Slay the Spire counting.
   With b boosters and a = m-b attack cards in hand the best play is
       j = min(b, k-1) boosters (the largest ones) and k-j attack cards,
   so damage = (product of the top j boosters) * (sum of the top (k-j) attacks).
   Since damage factorises into a booster part and an attack part, the sum over
   all hands splits into the product of two independent sums. */

static const int MOD = 998244353;
static const int MAXN = 1505;

long long C[MAXN][MAXN];
long long A[MAXN], Bv[MAXN];   /* sorted descending */

int n, m, k;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int i = 0; i < MAXN; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    }
    while (T--) {
        scanf("%d %d %d", &n, &m, &k);
        for (int i = 0; i < n; ++i) scanf("%lld", &Bv[i]);
        for (int i = 0; i < n; ++i) scanf("%lld", &A[i]);
        sort(Bv, Bv + n, greater<long long>());
        sort(A, A + n, greater<long long>());
        for (int i = 0; i < n; ++i) { Bv[i] %= MOD; A[i] %= MOD; }

        int D = m - k;   /* a - t == D in the first family */
        long long sumA = 0;
        for (int i = 0; i < n; ++i) sumA = (sumA + A[i]) % MOD;

        /* ---- booster part ---- */
        vector<long long> boostPart(m + 1, 0);
        if (k == 1) {
            for (int b = 0; b <= n && b <= m; ++b) boostPart[b] = C[n][b] % MOD;
        } else {
            /* b <= k-2 : product of all chosen boosters = elementary symmetric */
            vector<long long> es(k, 0);
            es[0] = 1;
            int hi = 0;
            for (int i = 0; i < n; ++i) {
                hi = min(hi + 1, k - 1);
                for (int j = hi; j >= 1; --j)
                    es[j] = (es[j] + es[j - 1] * Bv[i]) % MOD;
            }
            for (int b = 0; b <= k - 2 && b <= n; ++b) boostPart[b] = es[b];
            /* b >= k-1 : product of the top k-1 chosen boosters.
               P_i = sum of products of (k-2)-subsets of the cards before i. */
            vector<long long> ee(k, 0);
            ee[0] = 1;
            int lim = k - 2;   /* order of the elementary symmetric needed */
            int hi2 = 0;
            for (int i = 0; i < n; ++i) {
                long long Pi = (lim == 0) ? 1 : ee[lim];
                if (Pi) {
                    for (int b = k - 1; b <= n && b <= m - 1; ++b) {
                        int rest = b - (k - 1);
                        if (rest <= n - 1 - i) {
                            long long ways = C[n - 1 - i][rest];
                            boostPart[b] = (boostPart[b] + Bv[i] * Pi % MOD * ways) % MOD;
                        }
                    }
                }
                if (lim > 0) {
                    hi2 = min(hi2 + 1, lim);
                    for (int j = hi2; j >= 1; --j)
                        ee[j] = (ee[j] + ee[j - 1] * Bv[i]) % MOD;
                }
            }
        }

        /* ---- attack part ---- */
        vector<long long> attackPart(m + 1, 0);
        /* family 1: b in [0, k-2], a = m-b, t = k-b, need sum of the top t
           of every a-subset = all - (D smallest).  DP over the sorted
           ascending order, an element is "small" while fewer than D smaller
           ones are already taken. */
        vector<long long> Bot;
        if (D >= 0 && D <= n) {
            vector<long long> cnt(n + 1, 0), acc(n + 1, 0);
            cnt[0] = 1;
            for (int idx = n - 1; idx >= 0; --idx) {   /* ascending values */
                long long x = A[idx];
                for (int c = n - 1; c >= 0; --c) {
                    if (!cnt[c] && !acc[c]) continue;
                    int nc = c + 1;
                    long long add = acc[c];
                    if (c < D) add = (add + x * cnt[c]) % MOD;
                    acc[nc] = (acc[nc] + add) % MOD;
                    cnt[nc] = (cnt[nc] + cnt[c]) % MOD;
                }
            }
            Bot = acc;
        }
        for (int b = 0; b <= k - 2 && b <= n; ++b) {
            int a = m - b;
            if (a < 1 || a > n) continue;
            if (D > a) { attackPart[b] = 0; continue; }
            long long tot = C[n - 1][a - 1] * sumA % MOD;
            long long low = (D == 0) ? 0 : Bot[a];
            long long val = (tot - low) % MOD;
            if (val < 0) val += MOD;
            attackPart[b] = val;
        }
        /* family 2: t = 1, sum over a-subsets of the maximum */
        for (int b = max(0, k - 1); b <= n && b <= m - 1; ++b) {
            int a = m - b;
            if (a < 1 || a > n) continue;
            long long val = 0;
            for (int j = 0; j < n; ++j) {
                int rest = a - 1;
                if (rest <= n - 1 - j) val = (val + A[j] * C[n - 1 - j][rest]) % MOD;
            }
            attackPart[b] = val;
        }

        long long ans = 0;
        for (int b = 0; b <= m; ++b) {
            if (!boostPart[b] || !attackPart[b]) continue;
            ans = (ans + boostPart[b] * attackPart[b]) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
