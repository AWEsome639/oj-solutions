#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, M;
    cin >> N >> M;

    if ((__int128)N * N < M) {
        cout << -1 << "\n";
        return 0;
    }

    ll lim = (ll)sqrt((long double)M);
    while ((__int128)lim * lim < M) lim++;
    while (lim > 0 && (__int128)(lim - 1) * (lim - 1) >= M) lim--;

    ll upto = min(N, lim);
    ll ans = -1;
    for (ll a = 1; a <= upto; a++) {
        ll b = (M + a - 1) / a;
        if (b <= N) {
            ll x = a * b;
            if (ans == -1 || x < ans) ans = x;
        }
    }

    cout << ans << "\n";
    return 0;
}
