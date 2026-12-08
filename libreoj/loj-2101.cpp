// LOJ 2101 「TJOI2015」组合数学
// 每次从 (1,1) 沿右/下走到 (n,m), 每经过格子至多捡一块, 求捡完全部财宝的最少次数.
// 结论(最小流-最大割 / 带权 Dilworth): 答案 = 最大权"反链".
//   反链 = 一组格子, 任意两个互不可达, 即 行号递增时列号严格递减;
//   权 = 该组格子财宝数之和 (同一格子至多贡献一份, 故按格子计权).
// DP: F[i][j] = 只用 行<=i 且 列>=j 的格子能取到的最大反链权和
//   F[i][j] = max( F[i][j+1], F[i-1][j], a[i][j] + F[i-1][j+1] )
// 答案 F[n][1]; 滚动两行, O(NM) 时间 O(M) 内存.
#include <cstdio>
#include <algorithm>
#include <vector>

static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
static inline long long readLL() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int main() {
    int T = (int)readLL();
    while (T--) {
        int n = (int)readLL(), m = (int)readLL();
        std::vector<long long> prev(m + 2, 0), cur(m + 2, 0), row(m + 2, 0);
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) row[j] = readLL();
            cur[m + 1] = 0;
            for (int j = m; j >= 1; --j) {
                long long cand = std::max(cur[j + 1], prev[j]);
                long long cand2 = row[j] + prev[j + 1];
                cur[j] = (cand2 > cand) ? cand2 : cand;
            }
            std::swap(prev, cur);
        }
        printf("%lld\n", prev[1]);
    }
    return 0;
}
