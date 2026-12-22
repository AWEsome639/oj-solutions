#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, x, e = 0, o = 0;
    scanf("%d", &n);
    while(n--) {
        scanf("%d", &x);
        if(x % 2 == 0) ++e;
        else ++o;
    }
    long long ans = 1LL * e * (e-1) / 2 + 1LL * o * (o-1) / 2;
    printf("%lld\n", ans);
    return 0;
}