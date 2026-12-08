// LOJ 10164 「一本通 5.3 例 2」数字游戏
// 数位统计：count(x) = [1,x] 内从左到右各位不降的数的个数，答案 count(b)-count(a-1)。
// 枚举第一个失配位，后续 L 位可任取 >= 当前位的数字，方案数 = C(L + 9 - s, L)。
#include <cstdio>
#include <vector>
using namespace std;

static long long C[40][40];

static void initC(int N) {
    for (int i = 0; i <= N; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
    }
}

// 长度 L、每位数字取自 [s..9] 且非降的方案数
static inline long long ways(int L, int s) {
    if (L == 0) return 1;
    int q = 9 - s + 1;           // 可用数字个数
    if (q <= 0) return 0;
    return C[L + q - 1][L];      // 可重组合数
}

static long long countUpTo(long long x) {
    if (x <= 0) return 0;
    int d[16], n = 0;
    long long t = x;
    while (t) { d[n++] = (int)(t % 10); t /= 10; }
    for (int i = 0; i < n / 2; i++) { int tmp = d[i]; d[i] = d[n - 1 - i]; d[n - 1 - i] = tmp; }

    long long res = 0;
    // 位数更少的数：首位 s 取 1..9
    for (int L = 1; L < n; L++)
        for (int s = 1; s <= 9; s++) res += ways(L - 1, s);

    // 位数相同，逐位枚举
    int lo = 1;                  // 当前位允许的最小值（首位至少为 1）
    bool ok = true;
    for (int i = 0; i < n; i++) {
        int st = (i == 0) ? 1 : lo;
        for (int c = st; c < d[i]; c++) res += ways(n - i - 1, c);
        if (d[i] < lo) { ok = false; break; }
        lo = d[i];
    }
    if (ok) res += 1;            // x 自身
    return res;
}

int main() {
    initC(35);
    long long a, b;
    while (scanf("%lld %lld", &a, &b) == 2) {
        long long ans = countUpTo(b) - countUpTo(a - 1);
        printf("%lld\n", ans);
    }
    return 0;
}
