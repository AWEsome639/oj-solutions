#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    long long t = 1, a = 1;
    for (int i = 0; i < N; i++) {
        long long T, A;
        scanf("%lld %lld", &T, &A);
        long long k = 1;
        long long k1 = (t + T - 1) / T;
        long long k2 = (a + A - 1) / A;
        k = max(k1, k2);
        if (k < 1) k = 1;
        t = k * T;
        a = k * A;
    }
    printf("%lld\n", t + a);
    return 0;
}
