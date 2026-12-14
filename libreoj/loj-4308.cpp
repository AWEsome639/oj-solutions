#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, a, b;
        scanf("%lld %lld %lld", &n, &a, &b);
        long long qa = a / n, ra = a % n;
        long long qb = b / n, rb = b % n;
        long long f = n * qa * qb
                    + (ra + 1) * qb
                    + (rb + 1) * qa
                    + 1LL
                    + max(0LL, ra + rb - n + 1);
        printf("%lld\n", f - 1);
    }
    return 0;
}
// Time: O(t), Memory: O(1)
