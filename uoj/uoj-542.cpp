// UOJ #542 【统一省选2020】信号传递
// 提交形态：附件只有 ex_transfer*.in/.ans，无 *.h + grader.cpp => 标准 IO，必须有 main。
//
// 做法：对每个无序对 {u,v}，设 L 为位置靠左者、R 为靠右者（位置 p<q）：
//   代价 = cnt[L][R]*(q-p) + cnt[R][L]*k*(p+q)
//        = p*B(L,R) + q*A(L,R)
//   其中 A(L,R) = cnt[L][R] + k*cnt[R][L]，B(L,R) = k*cnt[R][L] - cnt[L][R]。
// 按位置从左到右放站，dp[S] 表示最左 |S| 个位置放了集合 S 的最小代价。
// 放下 x 到位置 p=|S|+1 时结算：
//   charge = p * ( TotB[x] + sum_{y in S} C[y][x] )
//   TotB[x] = k*In[x] - Out[x]，C[y][x] = (1-k)*cnt[y][x] + (1+k)*cnt[x][y]。
// 复杂度 O(2^m * m) 时间、O(2^m) 空间；m<=23 => 约 9.7e7 次转移。

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <algorithm>

static const int MAXM = 23;
static const int LOWB = 11;                     // 低位切 11 位，高位 12 位
static const int LOWM = 1 << LOWB;              // 2048
static const int HIGHM = 1 << (MAXM - LOWB);    // 4096

static int32_t cnt[MAXM][MAXM];
static int64_t TotB[MAXM];
static int32_t C[MAXM][MAXM];
static int32_t lowSum[LOWM][MAXM];
static int32_t highSum[HIGHM][MAXM];

static inline int readInt() {
    int c = getchar();
    while (c <= ' ' && c != EOF) c = getchar();
    int v = 0;
    while (c > ' ') { v = v * 10 + (c - '0'); c = getchar(); }
    return v;
}

int main() {
    int n = readInt();
    int m = readInt();
    int k = readInt();

    memset(cnt, 0, sizeof(cnt));
    int prev = readInt() - 1;
    for (int i = 1; i < n; ++i) {
        int cur = readInt() - 1;
        if (cur != prev) cnt[prev][cur]++;
        prev = cur;
    }

    // TotB[x] = k*In[x] - Out[x]
    for (int x = 0; x < m; ++x) {
        int64_t in = 0, out = 0;
        for (int y = 0; y < m; ++y) {
            in += cnt[y][x];
            out += cnt[x][y];
        }
        TotB[x] = (int64_t)k * in - out;
    }

    // C[y][x] = A(y,x) - B(x,y) = (1-k)*cnt[y][x] + (1+k)*cnt[x][y]
    for (int y = 0; y < m; ++y)
        for (int x = 0; x < m; ++x)
            C[y][x] = (int32_t)((1 - k) * cnt[y][x] + (1 + k) * cnt[x][y]);

    // 低位 / 高位分段和表：sum_{u in S} C[u][x] = lowSum[S&2047][x] + highSum[S>>11][x]
    memset(lowSum, 0, sizeof(lowSum));
    for (int S = 1; S < LOWM; ++S) {
        int b = __builtin_ctz((unsigned)S);
        int R = S & (S - 1);
        for (int x = 0; x < m; ++x) lowSum[S][x] = lowSum[R][x] + C[b][x];
    }
    memset(highSum, 0, sizeof(highSum));
    for (int S = 1; S < HIGHM; ++S) {
        int b = __builtin_ctz((unsigned)S) + LOWB;
        int R = S & (S - 1);
        if (b < m) {
            for (int x = 0; x < m; ++x) highSum[S][x] = highSum[R][x] + C[b][x];
        } else {
            for (int x = 0; x < m; ++x) highSum[S][x] = highSum[R][x];
        }
    }

    int total = 1 << m;
    int64_t *dp = (int64_t *)malloc(sizeof(int64_t) * (size_t)total);
    if (!dp) return 0;
    const int64_t INF = (int64_t)1 << 62;
    dp[0] = 0;
    for (int S = 1; S < total; ++S) {
        const int p = __builtin_popcount((unsigned)S);
        const int L = S & (LOWM - 1);
        const int H = S >> LOWB;
        const int32_t *ls = lowSum[L];
        const int32_t *hs = highSum[H];
        int64_t best = INF;
        int bits = S;
        while (bits) {
            int x = __builtin_ctz((unsigned)bits);
            bits &= bits - 1;
            int64_t q = (int64_t)ls[x] + (int64_t)hs[x];
            int64_t cand = dp[S ^ (1 << x)] + (int64_t)p * (TotB[x] + q);
            if (cand < best) best = cand;
        }
        dp[S] = best;
    }

    printf("%lld\n", (long long)dp[total - 1]);
    free(dp);
    return 0;
}
