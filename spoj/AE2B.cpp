#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a < 0 ? -a : a; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll K, N, x1, y1, x2, y2;
        scanf("%lld %lld %lld %lld %lld %lld", &K, &N, &x1, &y1, &x2, &y2);
        ll dx = x2 - x1, dy = y2 - y1;
        ll g = gcdll(K, N);
        bool ok = true;
        if (dx % g != 0 || dy % g != 0) ok = false;
        else {
            ll k = K / g, n = N / g;
            if ((k & 1LL) && (n & 1LL)) {
                ll ax = dx / g, ay = dy / g;
                if (((ax % 2) + 2) % 2 != ((ay % 2) + 2) % 2) ok = false;
            }
        }
        puts(ok ? "TAK" : "NIE");
    }
    return 0;
}
