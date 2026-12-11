#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;
typedef long long ll;
int main() {
    ll a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;
    ll S = a + b;
    ll disc = 1 + 8 * S;
    ll r = (ll)sqrt((double)disc);
    while ((r + 1) * (r + 1) <= disc) ++r;
    while (r * r > disc) --r;
    ll n = -1;
    if (r * r == disc && (r - 1) % 2 == 0) {
        ll cand = (r - 1) / 2;
        if (cand >= 1 && cand * (cand + 1) / 2 == S) n = cand;
    }
    if (n < 0) { puts("No"); return 0; }
    vector<ll> win;
    ll rem = a;
    for (ll v = n; v >= 1 && rem > 0; --v) {
        if (rem >= v) { win.push_back(v); rem -= v; }
    }
    if (rem != 0) { puts("No"); return 0; }
    printf("%lld", n);
    for (int i = (int)win.size() - 1; i >= 0; --i) printf(" %lld", win[i]);
    putchar('\n');
    return 0;
}
