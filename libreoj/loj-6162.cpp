// LibreOJ #6162 「美团 CodeM 初赛 Round A」身体训练
//
// 模型：队列 n 人相邻间隔 u 米，队尾者以 v_i 从队尾超到排头前方 u 米，
// 相对队形（其余人以 v 匀速）需要追 n*u 米，耗时 n*u/(v_i - v)。
// 每轮由队尾者跑一次 ⇒ 一轮共 n 次，跑序恰为初始队形的逆序。
// 初始队形等概率随机 ⇒ 逆序也等概率 ⇒ 对每个“第 j 个跑”的位置，人员均匀。
// 期望 = u * Σ_i Σ_{j=0}^{n-1} 1/(c_i - j*d_i - v)。
// 本题无模数，纯实数输出，保留 3 位小数。
#include <cstdio>
#include <vector>

int main() {
    int n = 0;
    double v = 0.0, u = 0.0;
    if (std::scanf("%d %lf %lf", &n, &v, &u) != 3) return 0;
    std::vector<double> c(n > 0 ? n : 0), d(n > 0 ? n : 0);
    for (int i = 0; i < n; ++i)
        if (std::scanf("%lf", &c[i]) != 1) return 0;
    for (int i = 0; i < n; ++i)
        if (std::scanf("%lf", &d[i]) != 1) return 0;

    // Kahan 补偿求和，抑制 1e6 项累加误差（长 double 在 arm64 上等同 double）
    long double sum = 0.0L, comp = 0.0L;
    for (int i = 0; i < n; ++i) {
        const long double ci = static_cast<long double>(c[i]);
        const long double di = static_cast<long double>(d[i]);
        const long double vv = static_cast<long double>(v);
        for (int j = 0; j < n; ++j) {
            const long double den =
                ci - static_cast<long double>(j) * di - vv;
            const long double term = 1.0L / den;
            const long double y = term - comp;
            const long double t = sum + y;
            comp = (t - sum) - y;
            sum = t;
        }
    }
    const long double ans = static_cast<long double>(u) * sum;
    std::printf("%.3f\n", static_cast<double>(ans));
    return 0;
}
