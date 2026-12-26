#include <bits/stdc++.h>
using namespace std;

int main() {
    int d;
    if (scanf("%d", &d) != 1) return 0;
    while (d--) {
        long long n, m;
        scanf("%lld %lld", &n, &m);
        long long a = n - m;
        long long b = (m - 1) / 2;
        printf("%d\n", ((a & b) == 0) ? 1 : 0);
    }
    return 0;
}
