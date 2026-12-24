#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int N;
    while (scanf("%d", &N) == 1 && N != 0) {
        vector<array<ll,3>> stones(N);
        ll g = 0;
        for (int i = 0; i < N; ++i) {
            scanf("%lld %lld %lld", &stones[i][0], &stones[i][1], &stones[i][2]);
            g = mygcd(g, stones[i][0]);
            g = mygcd(g, stones[i][1]);
            g = mygcd(g, stones[i][2]);
        }
        ll ans = 0;
        for (int i = 0; i < N; ++i) {
            ans += (stones[i][0] / g) * (stones[i][1] / g) * (stones[i][2] / g);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
