#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC377 C: existing pieces plus every in-grid knight-move target of them are
// forbidden. Encode each forbidden cell (r,c) as (r<<32)|c, sort and deduplicate.
// Answer = N*N - (# distinct forbidden cells). N*N <= 1e18 fits long long.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    int M;
    if (!(cin >> N >> M)) return 0;
    const int dr[8] = {2, 1, -1, -2, -2, -1, 1, 2};
    const int dc[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    vector<ll> keys;
    keys.reserve((size_t)M * 9);
    for (int i = 0; i < M; ++i) {
        ll a, b;
        cin >> a >> b;
        keys.push_back((a << 32) | b);
        for (int d = 0; d < 8; ++d) {
            ll na = a + dr[d];
            ll nb = b + dc[d];
            if (na >= 1 && na <= N && nb >= 1 && nb <= N) {
                keys.push_back((na << 32) | nb);
            }
        }
    }
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    ll ans = N * N - (ll)keys.size();
    cout << ans << '\n';
    return 0;
}
