#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC255 C: terms are A + i*D (0 <= i < N). First normalize to the ascending
// progression lo, lo+d, ..., lo+(N-1)*d with d=|D| and lo=min(A, A+(N-1)*D).
// - X <= lo or X >= hi: nearest endpoint.
// - otherwise let r = (X-lo) % d (all non-negative); nearest distance is
//   min(r, d-r).
// Values fit in signed 64-bit: |A|<=1e18, (N-1)*|D|<=1e18, so lo,hi within
// +-2e18 and all differences are <= about 1e18.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll X, A, D, N;
    if (!(cin >> X >> A >> D >> N)) return 0;
    if (D == 0) {
        ll diff = (X >= A) ? (X - A) : (A - X);
        cout << diff << '\n';
        return 0;
    }
    ll other = A + D * (N - 1);
    ll lo = min(A, other);
    ll hi = max(A, other);
    ll d = (D > 0) ? D : -D;
    if (X <= lo) { cout << (lo - X) << '\n'; return 0; }
    if (X >= hi) { cout << (X - hi) << '\n'; return 0; }
    ll r = (X - lo) % d;
    ll ans = min(r, d - r);
    cout << ans << '\n';
    return 0;
}
