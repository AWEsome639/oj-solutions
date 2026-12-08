#include <cstdio>
#include <cstring>
using namespace std;

// 10225 「一本通 6.5 练习 3」迷路 (SCOI 2009)
// N<=10, 边权 1..9, T<=1e9。把每个点拆成 9 个"时间层"结点： (u,k) 表示
// "在 u 上，还要再走 k 步才算真正到达"。边 u->v 权 w 变成
//   (u,0) -> (v,w-1)，以及 (v,k) -> (v,k-1) 的链。
// 这样"恰好 T 时刻"就是邻接矩阵的 T 次幂： 答案 = (M^T)[(0,0)][(N-1,0)] mod 2009。
// 矩阵规模 9N <= 90，快速幂 O((9N)^3 log T)。

static const int MOD = 2009;
static int S;

struct Mat {
    int a[90][90];
};

static Mat mul(const Mat &x, const Mat &y) {
    Mat r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < S; ++i) {
        for (int k = 0; k < S; ++k) {
            int xik = x.a[i][k];
            if (!xik) continue;
            const int *yk = y.a[k];
            int *ri = r.a[i];
            for (int j = 0; j < S; ++j)
                if (yk[j]) ri[j] = (ri[j] + xik * yk[j]) % MOD;
        }
    }
    return r;
}

int main() {
    int N;
    long long T;
    if (scanf("%d %lld", &N, &T) != 2) return 0;
    S = 9 * N;
    static Mat base;
    memset(&base, 0, sizeof(base));
    char line[32];
    for (int u = 0; u < N; ++u) {
        if (scanf("%31s", line) != 1) return 0;
        for (int v = 0; v < N; ++v) {
            int w = line[v] - '0';
            if (w >= 1 && w <= 9)
                base.a[u * 9 + 0][v * 9 + (w - 1)]++;
        }
    }
    for (int v = 0; v < N; ++v)                 // "还差 k 步" -> "还差 k-1 步"
        for (int k = 1; k <= 8; ++k)
            base.a[v * 9 + k][v * 9 + k - 1]++;
    static Mat res;                              // 单位阵
    memset(&res, 0, sizeof(res));
    for (int i = 0; i < S; ++i) res.a[i][i] = 1;
    while (T > 0) {                              // 矩阵快速幂
        if (T & 1) res = mul(res, base);
        base = mul(base, base);
        T >>= 1;
    }
    printf("%d\n", res.a[0 * 9 + 0][(N - 1) * 9 + 0] % MOD);
    return 0;
}
