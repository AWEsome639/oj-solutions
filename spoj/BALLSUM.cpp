#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    ll N, K;
    while (scanf("%lld %lld", &N, &K) == 2) {
        if (N == -1 && K == -1) break;
        ll total = N * (N - 1) / 2;
        if (total == 0) { printf("0\n"); continue; }
        ll t = (K - 1) / 2;
        if (t < 0) t = 0;
        ll good = t * (K - t - 1);
        if (good <= 0) { printf("0\n"); continue; }
        if (good >= total) { printf("1\n"); continue; }
        ll g = mygcd(good, total);
        printf("%lld/%lld\n", good / g, total / g);
    }
    return 0;
}
