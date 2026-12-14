#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    scanf("%lld %lld", &a, &b);
    long long total = b - a + 1;
    long long evens = b / 2 - (a - 1) / 2;
    long long odds = total - evens;
    long long ans = 2LL * (evens / 2 + odds / 2);
    printf("%lld\n", ans);
    return 0;
}
// Time: O(1), Memory: O(1)
