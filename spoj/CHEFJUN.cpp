#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
static ull modpow(ull a, ull e, ull m) {
    ull r = 1 % m; a %= m;
    while (e) { if (e & 1) r = (ull)((u128)r * a % m); a = (ull)((u128)a * a % m); e >>= 1; }
    return r;
}
static bool isPrime64(ull n) {
    if (n < 2) return false;
    for (ull p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (ull a : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL}) {
        if (a >= n) continue;
        ull x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = (ull)((u128)x * x % n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
static inline ll spiralValue(ll x, ll y) {
    if (x == 0 && y == 0) return 0;
    ll ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    ll r = ax > ay ? ax : ay;
    ll start = 1 + 4 * r * (r - 1);
    if (x == r && y >= -(r - 1) && y <= r) return start + (y + r - 1);
    if (y == r) return start + 2 * r + (r - 1 - x);
    if (x == -r) return start + 4 * r + (r - 1 - y);
    return start + 6 * r + (x + r - 1);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out; out.reserve(T * 4);
    while (T--) {
        ll x, y;
        scanf("%lld %lld", &x, &y);
        ll ans = -1;
        for (ll d = 0; ans < 0; ++d) {
            for (ll dx = -d; dx <= d; ++dx) {
                ll ad = dx < 0 ? -dx : dx;
                ll rem = d - ad;
                if (rem == 0) {
                    if (isPrime64((ull)spiralValue(x + dx, y))) { ans = d; break; }
                } else {
                    if (isPrime64((ull)spiralValue(x + dx, y + rem))) { ans = d; break; }
                    if (isPrime64((ull)spiralValue(x + dx, y - rem))) { ans = d; break; }
                }
            }
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
