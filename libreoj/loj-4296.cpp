#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ll l, r, a;
    scanf("%lld %lld %lld", &l, &r, &a);
    ll L = r - l + 1;
    ll q = L / a;
    ll rem = L % a;
    auto C2 = [](ll x) -> ll {
        if (x < 2) return 0;
        return x * (x - 1) / 2;
    };
    ll ans = rem * C2(q + 1) + (a - rem) * C2(q);
    printf("%lld\n", ans);
    return 0;
}
// Time: O(1), Memory: O(1)
