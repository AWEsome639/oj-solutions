#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int n;
    scanf("%d", &n);
    long long ans = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        long long a, p, x;
        scanf("%lld %lld %lld", &a, &p, &x);
        // Number of reductions before arrival: floor(a - 0.5)
        // But since reductions happen at t = 0.5, 1.5, ..., the number of reductions before time a is floor(a - 0.5) + 1 = floor(a + 0.5)
        // But more simply, the number of reductions before time a is floor(a - 0.5) + 1 = (long long)a
        // At time a, stock = x - floor(a - 0.5) - 1 = x - (long long)a
        if (x - a > 0) {
            ans = min(ans, p);
        }
    }
    if (ans == LLONG_MAX) printf("-1\n");
    else printf("%lld\n", ans);
    return 0;
}
