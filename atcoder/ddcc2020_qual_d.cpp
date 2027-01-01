#include <bits/stdc++.h>
using namespace std;
int main() {
    int M;
    if (scanf("%d", &M) != 1) return 1;
    long long L = 0, D = 0;
    for (int i = 0; i < M; i++) {
        long long d, c;
        scanf("%lld %lld", &d, &c);
        L += c;
        D += d * c;
    }
    long long ans = (L - 1) + (D - 1) / 9;
    printf("%lld\n", ans);
    return 0;
}
