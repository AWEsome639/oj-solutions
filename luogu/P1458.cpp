// P1458 顺序的分数：枚举所有最简分数 a/b（0≤a≤b≤n），按值升序输出
#include <cstdio>
#include <algorithm>
using namespace std;
struct F { int a, b; };
static F f[30000];
static int cnt_ = 0;
static int gcd_(int x, int y) { while (y) { int t = x % y; x = y; y = t; } return x; }
static bool lessF(const F &x, const F &y) { return (long long)x.a * y.b < (long long)y.a * x.b; }
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int b = 1; b <= n; ++b)
        for (int a = 0; a <= b; ++a)
            if (gcd_(a, b) == 1) { f[cnt_].a = a; f[cnt_].b = b; ++cnt_; }
    sort(f, f + cnt_, lessF);
    for (int i = 0; i < cnt_; ++i) printf("%d/%d\n", f[i].a, f[i].b);
    return 0;
}
