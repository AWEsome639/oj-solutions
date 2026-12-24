#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of consecutive integers from a to b
// sum = (a + b) * (b - a + 1) / 2
long long range_sum(long long a, long long b) {
    long long n = b - a + 1;
    // To avoid overflow, divide before multiply if possible
    if (n % 2 == 0) {
        n /= 2;
        return n * (a + b);
    } else {
        long long s = a + b;
        s /= 2;
        return n * s;
    }
}

int main() {
    int N;
    scanf("%d", &N);
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        total += range_sum(a, b);
    }
    printf("%lld\n", total);
    return 0;
}
