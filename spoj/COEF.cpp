#include <bits/stdc++.h>
using namespace std;

int main() {
    long long fact[13];
    fact[0] = 1;
    for (int i = 1; i <= 12; ++i) {
        fact[i] = fact[i - 1] * i;
    }

    int n, k;
    while (scanf("%d %d", &n, &k) == 2) {
        long long ans = fact[n];
        for (int i = 0; i < k; ++i) {
            int x;
            scanf("%d", &x);
            ans /= fact[x];
        }
        printf("%lld\n", ans);
    }

    return 0;
}
