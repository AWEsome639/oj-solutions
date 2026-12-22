#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll countSetBits(ll n) {
    ll total = 0;
    for (ll b = 1; b <= n; b <<= 1) {
        ll cycles = (n + 1) / (b << 1);
        total += cycles * b;
        ll rem = (n + 1) % (b << 1);
        if (rem > b) total += rem - b;
    }
    return total;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll n;
        scanf("%lld", &n);
        printf("%lld\n", countSetBits(n));
    }
    return 0;
}