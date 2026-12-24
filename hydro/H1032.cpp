#include <bits/stdc++.h>
using namespace std;
int main() {
    unsigned long long a, b, p;
    if (scanf("%llu %llu %llu", &a, &b, &p) != 3) return 0;
    a %= p;
    unsigned long long res = 1 % p;
    while (b > 0) {
        if (b & 1ULL) res = res * a % p;
        a = a * a % p;
        b >>= 1;
    }
    printf("%llu\n", res);
    return 0;
}
