#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC193 C: count integers in [1,N] not representable as a^b (a>=2, b>=2).
// Equivalently N - (# distinct perfect powers <= N). Any such power has
// base a <= sqrt(N), so enumerate a=2..sqrt(N) and all powers a^2,a^3,...<=N,
// inserting them into a set to deduplicate (e.g. 64=8^2=4^3=2^6).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    if (!(cin >> N)) return 0;
    set<ll> s;
    for (ll a = 2; a * a <= N; ++a) {
        ll v = a * a;
        while (v <= N) {
            s.insert(v);
            if (v > N / a) break;
            v *= a;
        }
    }
    cout << (N - (ll)s.size()) << '\n';
    return 0;
}
