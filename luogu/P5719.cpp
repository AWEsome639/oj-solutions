// Luogu P5719 - Classified averages.
// Split 1..n into multiples of k (class A) and the rest (class B).
// Print both averages with one decimal, space separated; empty class -> 0.0.
#include <cstdio>

int main() {
    int n = 0, k = 0;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    long long sumA = 0, sumB = 0;
    int cntA = 0, cntB = 0;
    for (int i = 1; i <= n; ++i) {
        if (i % k == 0) {
            sumA += i;
            ++cntA;
        } else {
            sumB += i;
            ++cntB;
        }
    }
    double avgA = cntA > 0 ? (double)sumA / cntA : 0.0;
    double avgB = cntB > 0 ? (double)sumB / cntB : 0.0;
    printf("%.1f %.1f\n", avgA, avgB);
    return 0;
}
