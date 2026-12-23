#include <bits/stdc++.h>
using namespace std;
int main() {
    long long L, R;
    if (scanf("%lld %lld", &L, &R) != 2) return 0;
    long long x = L ^ R;
    long long ans = 0;
    if (x != 0) {
        long long res = 1;
        while (x) { res <<= 1; x >>= 1; }
        ans = res - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
