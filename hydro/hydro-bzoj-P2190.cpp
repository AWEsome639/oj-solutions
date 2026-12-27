#include <bits/stdc++.h>
using namespace std;

// Euler's totient function sieve up to n
const int MAXN = 40000 + 5;
int phi[MAXN];

int main() {
    int n;
    scanf("%d", &n);

    if (n == 1) {
        printf("0\n");
        return 0;
    }

    // Initialize phi[i] = i
    for (int i = 0; i <= n; ++i) phi[i] = i;

    // Sieve for phi
    for (int i = 2; i <= n; ++i) {
        if (phi[i] == i) { // i is prime
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }

    long long ans = 1; // (0,0) always visible
    for (int i = 1; i < n; ++i) {
        ans += 2LL * phi[i];
    }
    printf("%lld\n", ans);
    return 0;
}
