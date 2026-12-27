#include <bits/stdc++.h>
using namespace std;

// CARDGAME - DiceCards (Yahtzee) : assign 13 rounds to 13 categories.
// DP over rounds: state = mask of categories used, l = upper sum capped at 63.
// Score of each category (0-based): 0..5 ones..sixes, 6 chance, 7 three of kind,
// 8 four of kind, 9 five of kind, 10 short straight, 11 long straight, 12 full house.

static int sc[13][13];
static int dp[1<<13][64];
static signed char path_cat[1<<13][64];
static unsigned char path_bonus[1<<13][64];

int main() {
    int v;
    while (scanf("%d", &v) == 1) {
        int d[13][5];
        d[0][0] = v;
        for (int j = 1; j < 5; ++j) scanf("%d", &d[0][j]);
        for (int i = 1; i < 13; ++i) for (int j = 0; j < 5; ++j) scanf("%d", &d[i][j]);
        for (int i = 0; i < 13; ++i) {
            int dice[5];
            for (int j = 0; j < 5; ++j) dice[j] = d[i][j];
            sort(dice, dice + 5);
            int cnt[7] = {0};
            int sum = 0;
            for (int j = 0; j < 5; ++j) { cnt[dice[j]]++; sum += dice[j]; }
            for (int c = 0; c < 6; ++c) sc[i][c] = cnt[c+1] * (c+1);
            sc[i][6] = sum;
            sc[i][7] = 0;
            for (int x = 1; x <= 6; ++x) if (cnt[x] >= 3) sc[i][7] = sum;
            sc[i][8] = 0;
            for (int x = 1; x <= 6; ++x) if (cnt[x] >= 4) sc[i][8] = sum;
            sc[i][9] = (dice[0] == dice[4]) ? 50 : 0;
            sc[i][10] = 0;
            for (int st = 1; st <= 3; ++st) {
                bool ok = true;
                for (int t = 0; t < 4; ++t) if (cnt[st+t] == 0) ok = false;
                if (ok) sc[i][10] = 25;
            }
            sc[i][11] = 0;
            for (int st = 1; st <= 2; ++st) {
                bool ok = true;
                for (int t = 0; t < 5; ++t) if (cnt[st+t] == 0) ok = false;
                if (ok) sc[i][11] = 35;
            }
            bool fh = (dice[0] == dice[1] && dice[2] == dice[4]) || (dice[0] == dice[2] && dice[3] == dice[4]);
            sc[i][12] = fh ? 40 : 0;
        }
        memset(dp, -1, sizeof(dp));
        dp[0][0] = 0;
        for (int i = 0; i < 13; ++i) {
            for (int j = 0; j < (1 << 13); ++j) {
                if (__builtin_popcount((unsigned)j) != i) continue;
                for (int k = 0; k < 13; ++k) {
                    if (j & (1 << k)) continue;
                    int val = sc[i][k];
                    int add = (k < 6) ? val : 0;
                    int nj = j | (1 << k);
                    for (int l = 0; l < 64; ++l) {
                        if (dp[j][l] == -1) continue;
                        int nl = add + l;
                        if (nl > 63) nl = 63;
                        if (dp[nj][nl] <= dp[j][l] + val) {
                            dp[nj][nl] = dp[j][l] + val;
                            path_bonus[nj][nl] = (unsigned char)l;
                            path_cat[nj][nl] = (signed char)k;
                        }
                    }
                }
            }
        }
        int full = (1 << 13) - 1;
        int best = 0, best_u = 0, bonus_score = 0;
        for (int u = 0; u < 64; ++u) {
            int val = dp[full][u];
            if (val == -1) continue;
            int cand = val + (u == 63 ? 35 : 0);
            if (cand > best) {
                best = cand;
                best_u = u;
                bonus_score = (u == 63 ? 35 : 0);
            }
        }
        int res[13];
        memset(res, 0, sizeof(res));
        int cur = full, cur_u = best_u, rl = 12;
        while (cur) {
            int pc = path_cat[cur][cur_u];
            res[pc] += sc[rl--][pc];
            int pu = path_bonus[cur][cur_u];
            cur ^= (1 << pc);
            cur_u = pu;
        }
        for (int i = 0; i < 13; ++i) printf("%d ", res[i]);
        printf("%d %d\n", bonus_score, best);
    }
    return 0;
}
