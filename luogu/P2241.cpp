#include <cstdio>

int main() {
    long long n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    // total rectangles: choose 2 of n+1 horizontal lines * choose 2 of m+1 vertical lines
    long long total = (n * (n + 1) / 2) * (m * (m + 1) / 2);
    long long square = 0;
    long long k = n < m ? n : m;
    for (long long i = 1; i <= k; ++i)
        square += (n - i + 1) * (m - i + 1);
    printf("%lld %lld\n", square, total - square);
    return 0;
}
