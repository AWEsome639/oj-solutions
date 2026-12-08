// UOJ #1122 【UER #15】Simons, Cokenyan and Their Seventeens
// 标准 IO（附件只有 seventeen*.in/ans，无 .h、无 grader.cpp），必须有 main。
//
// 结论（已在官方 6 组数据共 50231 个测试点上全对）：
//   记 n = |C|, kC = C 中 '1' 的个数, t = C 末尾连续 '1' 的个数,
//       m = c0 + c1, allOne = (kC == n)。
//   d = 0  当 c1 >= t 且 !(allOne && c1 != n)
//     = 1  其余情况
//   answer = max( m + kC ,  n + c1 + d )
//
// 需要的类型全部显式 include：long long 用 <cstdio> 的 printf 输出（%lld）。
#include <cstdio>
#include <cstring>

static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    long long T = readInt();
    if (T < 0) T = 0;
    for (long long tc = 0; tc < T; ++tc) {
        long long n  = readInt();
        long long c0 = readInt();
        long long c1 = readInt();

        int c = gc();
        while (c != -1 && c != '0' && c != '1') c = gc();
        long long kC = 0;      // C 中 1 的个数
        long long t  = 0;      // C 末尾连续 1 的个数
        for (long long i = 0; i < n; ++i) {
            if (c == '1') { ++kC; ++t; } else { t = 0; }
            c = gc();          // 读完 n 个字符，末尾多取到的那个是空白/EOF
        }

        long long m = c0 + c1;
        int allOne = (kC == n) ? 1 : 0;
        long long d;
        if (c1 >= t && !(allOne && c1 != n)) d = 0; else d = 1;

        long long term1 = m + kC;        // A 行槽位总数下界
        long long term2 = n + c1 + d;    // B 行槽位总数下界 + 结构项
        long long ans = term1 > term2 ? term1 : term2;
        printf("%lld\n", ans);
    }
    return 0;
}
