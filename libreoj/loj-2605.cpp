#include <bits/stdc++.h>
using namespace std;

/* ax = 1 (mod b): extended Euclid, then shift x into [1, b). */

long long exgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

int main() {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 1 + 1) return 0;
    long long x, y;
    exgcd(a, b, x, y);
    x %= b;
    if (x <= 0) x += b;
    printf("%lld\n", x);
    return 0;
}
