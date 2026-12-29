#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    if (!(cin >> k)) return 0;
    vector<ll> a(k);
    ll total = 0;
    for (int i = 0; i < k; i++) { cin >> a[i]; total += a[i]; }
    sort(a.begin(), a.end(), greater<ll>());
    ll basis[31] = {0};
    ll kept = 0;
    for (ll x : a) {
        ll v = x;
        for (int b = 30; b >= 0; b--) {
            if (((v >> b) & 1LL) == 0) continue;
            if (!basis[b]) {
                basis[b] = v;
                kept += x;
                v = 0;
                break;
            }
            v ^= basis[b];
        }
    }
    cout << (total - kept) << "\n";
    return 0;
}
