#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;
static const int MAXN = 100005;
static int a[MAXN];
static long long bll[MAXN];
static double c[MAXN];
int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &bll[i]);
    double lo = 0.0, hi = 1000000.0;
    for (int it = 0; it < 70; ++it) {
        double mid = (lo + hi) * 0.5;
        for (int i = 0; i < n; ++i) c[i] = (double)a[i] - mid * (double)bll[i];
        nth_element(c, c + k, c + n, greater<double>());
        double s = 0.0;
        for (int i = 0; i < k; ++i) s += c[i];
        if (s >= 0.0) lo = mid; else hi = mid;
    }
    printf("%.10f\n", lo);
    return 0;
}
