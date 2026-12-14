#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int M;
ll L;
int sz;
vector<ll> f;

void add(ll w, ll v, ll c) {
    for (ll s = 1; c > 0; c -= s, s *= 2) {
        ll k = min(s, c);
        ll ad = k * w;
        ll dl = k * v;
        if (w > 0) {
            for (int i = sz; i >= ad; i--)
                f[i] = max(f[i], f[i - (int)ad] + dl);
        } else {
            for (int i = 0; i <= sz + ad; i++)
                f[i] = max(f[i], f[i - (int)ad] + dl);
        }
    }
}

int main() {
    scanf("%d %lld", &M, &L);
    vector<ll> a(2 * M + 1), b(2 * M + 1);
    ll dl = 0, ad = 0, sum = 0;
    for (int i = 0; i <= 2 * M; i++) {
        scanf("%lld", &a[i]);
        b[i] = a[i];
        ll u = i - M;
        if (u < 0) dl += a[i] * u;
        if (u > 0) ad += a[i] * u;
        sum += a[i] * u;
    }
    if (L < dl || L > ad) { printf("impossible\n"); return 0; }
    if (sum > L) {
        for (int i = 2 * M; i > M; i--) {
            ll u = i - M;
            ll take = min(a[i], (sum - L) / u);
            b[i] -= take;
            sum -= take * u;
        }
    } else {
        for (int i = 0; i < M; i++) {
            ll u = i - M; // negative
            ll take = min(a[i], (L - sum) / (-u));
            b[i] -= take;
            sum -= take * u;
        }
    }
    sz = 2 * M * M;
    f.assign(sz + 1, -1e18);
    int base = M * M - (int)L + (int)sum;
    if (base < 0 || base > sz) { printf("impossible\n"); return 0; }
    f[base] = 0;
    for (int i = 0; i <= 2 * M; i++) f[base] += b[i];
    for (int i = 0; i <= 2 * M; i++) {
        if (i == M) continue;
        ll u = i - M;
        if (b[i]) add(-u, -1, min(b[i], (ll)sz));
        if (a[i] - b[i]) add(u, 1, min(a[i] - b[i], (ll)sz));
    }
    int target = M * M;
    if (f[target] < 0) printf("impossible\n");
    else printf("%lld\n", f[target]);
    return 0;
}
// Time: O(M^2 log A), Memory: O(M^2)
