#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

// Function to compute GCD of two numbers
long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
    }
    long long res = a[0];
    for (int i = 1; i < n; ++i) {
        res = gcd(res, a[i]);
    }
    printf("%lld\n", res);
    return 0;
}
