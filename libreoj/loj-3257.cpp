#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

int main() {
    ull n;
    if (scanf("%llu", &n) != 1) return 0;
    if (n == 0) {
        printf("Yes\n1 1\n");
        return 0;
    }
    if (n == 1 || n == 4 || n % 4 == 2) {
        printf("No\n");
        return 0;
    }
    ll x, y;
    if (n % 2 == 1) {
        x = (ll)((n + 1) / 2);
        y = (ll)((n - 1) / 2);
    } else {
        ull q = n / 4;
        x = (ll)q + 1;
        y = (ll)q - 1;
    }
    printf("Yes\n%lld %lld\n", x, y);
    return 0;
}
