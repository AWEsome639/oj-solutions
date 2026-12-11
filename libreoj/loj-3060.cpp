#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
vector<ll> A, K;

static ll cntGreater(ll v, ll &sg) {
    ll cnt = 0;
    sg = 0;
    for (int i = 0; i < n; i++) {
        ll full = A[i] / K[i];
        if (K[i] > v) { cnt += full; sg += full * K[i]; }
        ll r = A[i] % K[i];
        if (r > 0 && r > v) { cnt += 1; sg += r; }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll s;
    if (!(cin >> n >> s)) return 0;
    A.resize(n);
    K.resize(n);
    ll base = 0, total = 0;
    for (int i = 0; i < n; i++) {
        cin >> A[i] >> K[i];
        base += A[i];
        total += (A[i] + K[i] - 1) / K[i];
    }
    if (total <= s) { cout << 0 << "\n"; return 0; }

    ll lo = 0, hi = 1000000000LL, bestT = 1000000000LL;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
        ll dummy;
        ll c = cntGreater(mid, dummy);
        if (c < s) { bestT = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    ll sg;
    ll c0 = cntGreater(bestT, sg);
    ll gain = sg + (s - c0) * bestT;
    cout << base - gain << "\n";
    return 0;
}
