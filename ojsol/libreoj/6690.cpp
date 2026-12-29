// LOJ 6690 「MtOI2019」灵梦的计算器
// f(x)=x^a+x^b 在 x>=4 上严格单调递增；计算器显示 floor(f(n))=k。
// 满足 floor(f(n'))=k 的 n' 区间为 [g(k), g(k+1))，宽度 g(k+1)-g(k)。
// 由反函数定理 g'(k)=1/f'(g(k))，区间窄，以 n 处导数近似：
// f'(x)=a x^{a-1}+b x^{b-1}，答案 ≈ 1/(a n^{a-1}+b n^{b-1})。
// SPJ 绝对/相对误差 1e-2，本地随机对拍最大相对误差约 1.7e-4。
#include <bits/stdc++.h>
using namespace std;

typedef unsigned int uint;

namespace Mker {
uint sd;
int op;

inline uint uint_rand() {
    sd ^= sd << 13;
    sd ^= sd >> 7;
    sd ^= sd << 11;
    return sd;
}
inline double get_n() {
    double x = (double)(uint_rand() % 100000) / 100000.0;
    return x + 4;
}
inline double get_k() {
    double x = (double)(uint_rand() % 100000) / 100000.0;
    return (x + 1) * 5;
}
inline void read(double &n, double &a, double &b) {
    n = get_n();
    a = get_k();
    if (op) b = a;
    else b = get_k();
}
}

int main() {
    int T;
    Mker::op = 0;
    char line[256];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    // 部分测试点输入只给 T 与 seed，缺 op；参考程序全局 op 默认为 0，此处同样默认 0。
    sscanf(line, "%d %u %d", &T, &Mker::sd, &Mker::op);
    double sum = 0.0;
    for (int i = 0; i < T; ++i) {
        double n, a, b;
        Mker::read(n, a, b);
        double fp = a * pow(n, a - 1.0) + b * pow(n, b - 1.0);
        sum += 1.0 / fp;
    }
    printf("%.8f\n", sum);
    return 0;
}
