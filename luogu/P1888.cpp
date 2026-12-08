// P1888 Trigonometry: three side lengths of a right triangle, in any order.
// The sine of the smaller acute angle is the smallest side over the largest side.
// Print it as a reduced fraction "numerator/denominator". Sides up to 1e9.
#include <cstdio>
#include <algorithm>
using namespace std;
long long gcdll(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}
int main() {
    long long a[3];
    if (scanf("%lld %lld %lld", &a[0], &a[1], &a[2]) != 3) return 0;
    sort(a, a + 3);
    long long g = gcdll(a[0], a[2]);
    printf("%lld/%lld\n", a[0] / g, a[2] / g);
    return 0;
}
