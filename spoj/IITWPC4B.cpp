#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long n;
        scanf("%lld", &n);
        __int128 num;
        if ((n & 1LL) == 0) num = (__int128)n * n;
        else num = (__int128)(n + 3) * (n + 3);
        long long ans = (long long)((num + 24) / 48);
        printf("%lld\n", ans);
    }
    return 0;
}
