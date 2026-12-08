// UOJ #706 【UER #10】随机薅羊毛
//
// 模型：设 E_i = 当前已选定第 i 台、即将抽一次的期望剩余次数。
//   E_i = 1 + (1-p_i)/(n-1) * sum_{j != i} E_j        (失败后才换机，且等概率换到 n-1 台之一)
//   S = sum_i E_i,  p_i = a_i/1e6
// 令 d_i = n-1+q_i = n-p_i, q_i = 1-p_i，代入并解出
//   S = A/(A-1),  A = sum_i 1/(n-p_i)      => 答案 = S/n = (1+D) / (n*D)
// 其中 D = A-1 = sum_i p_i / (n*(n-p_i))  —— 直接算 D，避免 A-1 的灾难性抵消
//   p_i/(n*(n-p_i)) = a_i / ( n*(n*1e6 - a_i) )   （分子分母同乘 1e6，分母为精确整数）
// 累加用 Neumaier 补偿：n=1e6 时朴素的 A-1 误差可达 1e-10，远超 A-1 本身 ~1e-12。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>

namespace {

const long long MAXN = 1000000;
const long long SCALE = 1000000;

// 只读 stdin 的快速整数读入（用 fread 缓冲，不碰任何文件）。
char ibuf[1 << 16];
size_t ipos = 0, ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

// 返回 -1 表示读不到更多整数
inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (x > (long long)4e18) {           // 输入越界，直接终止
            fprintf(stderr, "input integer overflow\n");
            abort();
        }
        c = gc();
    }
    return x;
}

}  // namespace

int main() {
    long long n = readInt();
    if (n < 2 || n > MAXN) {                 // 2 <= n <= 1e6
        fprintf(stderr, "n out of range: %lld\n", n);
        abort();
    }

    const long long nden = n * SCALE;        // n*1e6 <= 1e12，精确
    long double sum = 0.0L, comp = 0.0L;     // Neumaier 补偿求和
    for (long long i = 0; i < n; ++i) {
        long long a = readInt();
        if (a < 1 || a >= SCALE) {           // 1 <= a_i < 1e6
            fprintf(stderr, "a[%lld] out of range: %lld\n", i, a);
            abort();
        }
        // t = a / (n * (n*1e6 - a)) ，分母 n*(nden-a) <= 1e6*1e12 = 1e18，long long 精确
        long double t = (long double)a / (long double)(n * (nden - a));
        long double s = sum + t;
        if (fabsl(sum) >= fabsl(t)) comp += (sum - s) + t;
        else                       comp += (t - s) + sum;
        sum = s;
    }
    if (readInt() != -1) {                   // 数字个数必须恰好为 n
        fprintf(stderr, "extra data after %lld integers\n", n);
        abort();
    }

    long double D = sum + comp;              // D = A-1
    if (!(D > 0.0L)) {                        // 正常输入下必然成立；防御性断言
        fprintf(stderr, "D must be positive\n");
        abort();
    }
    long double ans = (1.0L + D) / ((long double)n * D);
    printf("%.12Lf\n", ans);
    return 0;
}
