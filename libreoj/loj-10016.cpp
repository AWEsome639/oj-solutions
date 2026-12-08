#include <cstdio>
#include <algorithm>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        double H, h, D;
        scanf("%lf %lf %lf", &H, &h, &D);
        // 人站在离灯泡水平距离 x 处，影子长度 f(x)。
        // 影子全在地上: x + h*x/(H-h) <= D 时 f = h*x/(H-h)
        // 否则影子远端落到墙上: f = (D-x) + H - (H-h)*D/x
        auto f = [&](double x) -> double {
            if (x <= 1e-15) return 0.0;
            double g = h * x / (H - h);          // 若影子全在地面上的长度
            if (x + g <= D) return g;            // 远端未到墙
            return (D - x) + (H - (H - h) * D / x); // 地面一段 + 墙上一段
        };
        double lo = 0.0, hi = D;
        for (int it = 0; it < 200; ++it) {       // 单峰函数三分求极大值
            double m1 = lo + (hi - lo) / 3.0;
            double m2 = hi - (hi - lo) / 3.0;
            if (f(m1) < f(m2)) lo = m1; else hi = m2;
        }
        double ans = max(f(lo), f(hi));
        ans = max(ans, f(D));
        printf("%.3f\n", ans);
    }
    return 0;
}
