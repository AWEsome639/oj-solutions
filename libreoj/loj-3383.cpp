#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll g, h;
        scanf("%lld %lld", &g, &h);
        i128 power = 1;
        while (power <= (i128)g) power *= (i128)h;
        i128 b = ((power + (i128)g - 1) / (i128)g) * (i128)g;
        i128 a = (i128)h * b + (i128)g;
        printf("%lld %lld\n", (ll)a, (ll)b);
    }
    return 0;
}
