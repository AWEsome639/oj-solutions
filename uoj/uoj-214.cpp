// UOJ #214 【UNR #1】合唱队形   standard IO + main
// E[tau] = sum_{empty != S subset of feasible intervals} (-1)^{|S|+1} * K * H_{|U(S)|}
//  where K = total courses, U(S) = union of required (student,note) pairs, H = harmonic
// two exact engines: DFS enumeration of subsets (|I| <= 22) / sliding-window DP (|I| > 22 => m <= 8)
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
using namespace std;
static const long long MOD = 998244353;
static int n, m, K, idxI, bound, W;
static char s[64];
static int tlen[64];
static char tt[64][64];
static int Ilist[64];
static long long invv[1024], Hh[1024];
static unsigned int have[64];
static long long ans;

static long long pw(long long b, long long e) {
    long long r = 1; b %= MOD;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

// ---------- engine 1: enumerate every subset, incremental union size ----------
static void dfs(int pos, int cnt, int tot) {
    if (pos == idxI) {
        if (tot > 0) {
            long long term = (long long)K % MOD * Hh[tot] % MOD;
            if (cnt & 1) ans = (ans + term) % MOD;
            else ans = (ans - term) % MOD;
        }
        return;
    }
    dfs(pos + 1, cnt, tot);                       // interval not in S
    int L = Ilist[pos], stk[64], sc = 0, add = 0;
    for (int j = 0; j < m; j++) {
        int i = L + j, c = s[j] - 'a';
        if (!((have[i] >> c) & 1u)) { have[i] |= 1u << c; add++; stk[sc++] = i * 32 + c; }
    }
    dfs(pos + 1, cnt + 1, tot + add);             // interval in S
    for (int q = 0; q < sc; q++) have[stk[q] / 32] &= ~(1u << (stk[q] % 32));
}

// ---------- engine 2: DP on (last m-1 decisions, union size) ----------
static int delta[64][4096];
static long long cur[4096][1024], nxt[4096][1024];

static void solveDP() {
    W = (m - 1 > 0) ? (1 << (m - 1)) : 1;
    for (int p = 0; p < idxI; p++) {
        int L = Ilist[p];
        for (int mask = 0; mask < W; mask++) {
            int add = 0;
            for (int j = 0; j < m; j++) {
                int i = L + j, c = s[j] - 'a'; bool dup = false;
                for (int k = 1; k <= m - 1 && p - k >= 0; k++) {
                    if (!((mask >> (k - 1)) & 1)) continue;
                    int Lp = Ilist[p - k];
                    if (Lp >= i - m + 1 && s[i - Lp] - 'a' == c) { dup = true; break; }
                }
                if (!dup) add++;
            }
            delta[p][mask] = add;
        }
    }
    for (int mask = 0; mask < W; mask++) memset(cur[mask], 0, sizeof(long long) * (bound + 1));
    cur[0][0] = 1;
    for (int p = 0; p < idxI; p++) {
        for (int mask = 0; mask < W; mask++) memset(nxt[mask], 0, sizeof(long long) * (bound + 1));
        int lim = bound;
        for (int mask = 0; mask < W; mask++) for (int t = 0; t <= lim; t++) {
            long long v = cur[mask][t]; if (!v) continue;
            int nskip = ((mask << 1) & (W - 1));
            nxt[nskip][t] = (nxt[nskip][t] + v) % MOD;
            int ntake = (((mask << 1) | 1) & (W - 1)), nt = t + delta[p][mask];
            if (nt <= lim) nxt[ntake][nt] = (nxt[ntake][nt] - v) % MOD;
        }
        for (int mask = 0; mask < W; mask++) memcpy(cur[mask], nxt[mask], sizeof(long long) * (bound + 1));
    }
    long long tot = 0;
    for (int mask = 0; mask < W; mask++) for (int t = 1; t <= bound; t++) tot = (tot + cur[mask][t] * Hh[t]) % MOD;
    ans = (-(long long)K % MOD * tot) % MOD;
    ans = (ans % MOD + MOD) % MOD;
}

int main() {
    invv[1] = 1;
    for (int i = 2; i < 1024; i++) invv[i] = (MOD - MOD / i) * invv[MOD % i] % MOD;
    Hh[0] = 0;
    for (int i = 1; i < 1024; i++) Hh[i] = (Hh[i - 1] + invv[i]) % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d %d", &n, &m) != 2) return 0;
        K = 0;
        for (int i = 1; i <= n; i++) { scanf("%63s", tt[i]); tlen[i] = (int)strlen(tt[i]); K += tlen[i]; }
        scanf("%63s", s);
        idxI = 0; bound = 0;
        for (int L = 1; L + m - 1 <= n; L++) {
            bool ok = true;
            for (int j = 0; j < m && ok; j++) {
                char need = s[j]; bool f = false;
                for (int q = 0; q < tlen[L + j]; q++) if (tt[L + j][q] == need) { f = true; break; }
                if (!f) ok = false;
            }
            if (ok) Ilist[idxI++] = L;
        }
        if (idxI == 0) { puts("-1"); continue; }
        for (int i = 0; i <= n; i++) have[i] = 0;
        {   // bound = number of distinct pairs ever required
            for (int p = 0; p < idxI; p++) { int L = Ilist[p];
                for (int j = 0; j < m; j++) { int i = L + j, c = s[j] - 'a';
                    if (!((have[i] >> c) & 1u)) { have[i] |= 1u << c; bound++; } } }
            for (int i = 0; i <= n; i++) have[i] = 0;
        }
        ans = 0;
        if (idxI <= 22) dfs(0, 0, 0);
        else solveDP();
        ans = (ans % MOD + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
