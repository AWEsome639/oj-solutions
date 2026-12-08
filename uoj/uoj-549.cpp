// UOJ #549 【UNR #4】序列妙妙值
// 做法：前缀异或 s[0..n]，则 dp[t][j] = min_{i<j} ( dp[t-1][i] + (s[i] xor s[j]) )
//   代价里的异或按高低 8 位拆分：s[i] xor s[j] = 256*(u_i xor u_j) + (l_i xor l_j)
//   对每个高 8 位桶 U 维护 A_U[l] = min( g_i + (l_i xor l) ) (i 落在桶 U)，
//   则查询 = min_U ( 256*(U xor u_j) + A_U[l_j] )。
//   插入 O(256)，查询 O(256)，每层 O(512 n)，总 O(k * 512 * n)。
#include <cstdio>
#include <cstring>

static const int HALF = 256;             // 每半 8 位
static const int NVAL = HALF * HALF;     // 2^16
static const int INF = 1 << 29;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static int readInt() {
    while (ipos < ilen) {
        char c = ibuf[ipos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') { ++ipos; continue; }
        break;
    }
    int x = 0;
    while (ipos < ilen) {
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

static int a[60005];
static int s[60005];
static int A[NVAL];          // A[l * HALF + U] = 桶 U 中 min( g_i + (l_i xor l) )
static int dpPrev[60005];
static int dpCur[60005];

static char obuf[1 << 22];
static int opos = 0;

static void writeInt(int x) {
    char tmp[12];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
    while (len > 0) obuf[opos++] = tmp[--len];
}

int main() {
    FILE *fin = stdin;
    ilen = (int)fread(ibuf, 1, sizeof(ibuf) - 1, fin);
    ibuf[ilen] = 0;

    int n = readInt();
    int k = readInt();
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    s[0] = 0;
    for (int i = 1; i <= n; ++i) s[i] = s[i - 1] ^ a[i];

    for (int i = 0; i <= n; ++i) { dpPrev[i] = INF; dpCur[i] = INF; }
    dpPrev[0] = 0;

    for (int t = 1; t <= k; ++t) {
        for (int i = 0; i < NVAL; ++i) A[i] = INF;

        for (int j = t; j <= n; ++j) {
            int i = j - 1;                       // 把 i 插入（i < j 保证）
            int g = dpPrev[i];
            if (g < INF) {
                int v = s[i];
                int u = v >> 8;
                int l = v & (HALF - 1);
                int *base = A + u;               // 每步跨 HALF
                for (int lp = 0; lp < HALF; ++lp) {
                    int cand = g + (l ^ lp);
                    int idx = lp * HALF;
                    if (cand < base[idx]) base[idx] = cand;
                }
            }

            int x = s[j];
            int ux = x >> 8;
            int lx = x & (HALF - 1);
            const int *row = A + lx * HALF;      // 连续 256 个 int
            int best = INF;
            for (int U = 0; U < HALF; ++U) {
                int cand = ((U ^ ux) << 8) + row[U];
                if (cand < best) best = cand;
            }
            dpCur[j] = best;
        }

        memcpy(dpPrev, dpCur, sizeof(int) * (size_t)(n + 1));
        for (int i = 0; i <= n; ++i) dpCur[i] = INF;
    }

    for (int j = k; j <= n; ++j) {
        if (j > k) obuf[opos++] = ' ';
        writeInt(dpPrev[j]);
    }
    obuf[opos++] = '\n';
    fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
