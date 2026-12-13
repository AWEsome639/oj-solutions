#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        long long n, m;
        scanf("%lld %lld", &n, &m);
        long long piles = (n + m - 1) / m;
        long long moves = n - piles;
        printf("%d\n", (moves & 1) ? 0 : 1);
    }
    return 0;
}
// Time: O(T), Memory: O(1)
