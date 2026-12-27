#include <bits/stdc++.h>
using namespace std;

// Fast doubling Fibonacci: returns pair {F(n), F(n+1)} mod m
pair<long long, long long> fib(long long n, long long m) {
    if (n == 0) return {0, 1};
    auto p = fib(n >> 1, m);
    long long a = p.first, b = p.second;
    long long c = (a * ((2 * b % m - a + m) % m)) % m;
    long long d = (a * a % m + b * b % m) % m;
    if (n & 1) return {d, (c + d) % m};
    else return {c, d};
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, m;
        scanf("%lld%lld", &n, &m);
        long long F = fib(n + 4, m).first;
        long long ans = ((F - 3) % m + m) % m;
        printf("%lld\n", ans);
    }
    return 0;
}
