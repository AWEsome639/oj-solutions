#include <bits/stdc++.h>
// Divisor sum problem: sum_{i=1}^m f(i) = sum_{d=1}^m floor(m/d)
using namespace std;

int main() {
    int m;
    scanf("%d", &m);
    long long ans = 0;
    for (int d = 1; d <= m; ++d) {
        ans += m / d;
    }
    printf("%lld\n", ans);
    return 0;
}
