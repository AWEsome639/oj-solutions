#include <cstdio>
#include <algorithm>
using namespace std;

int n;
long long A, B, C;
int p[32];
int at_[32];

long long gcdll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        scanf("%d %lld %lld %lld", &n, &A, &B, &C);
        for (int i = 0; i < n; i++) scanf("%d", &p[i]);
        sort(p, p + n, [](int x, int y) { return x > y; });
        int ord[32];
        for (int i = 0; i < n; i++) ord[i] = i;
        sort(ord, ord + n, [](int x, int y) {
            double cx = (n - 1) / 2.0;
            double dx = x - cx; if (dx < 0) dx = -dx;
            double dy = y - cx; if (dy < 0) dy = -dy;
            if (dx != dy) return dx < dy;
            return x < y;
        });
        for (int i = 0; i < n; i++) at_[ord[i]] = p[i];
        long long acc = 0;
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++) {
                long long d = b - a;
                long long f = A * d * d + B * d;
                acc += 2LL * at_[a] * at_[b] * f;
            }
        long long num = C * 10000LL + acc;
        long long den = 10000LL;
        long long g = gcdll(num, den);
        if (g == 0) g = 1;
        printf("%lld/%lld\n", num / g, den / g);
    }
    return 0;
}
