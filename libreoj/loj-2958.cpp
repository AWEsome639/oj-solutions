#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    ll l, r, A, B, d;
};

map<ll, Node> mp;

map<ll, Node>::iterator split(ll pos) {
    if (pos > 1000000000LL) return mp.end();
    auto it = mp.lower_bound(pos);
    if (it != mp.end() && it->second.l == pos) return it;
    --it;
    Node u = it->second;
    mp.erase(it);
    mp[u.l] = Node{u.l, pos - 1, u.A, u.B, u.d};
    mp[pos] = Node{pos, u.r, u.A, u.B, u.d + (pos - u.l)};
    return mp.find(pos);
}

ll floor_sum(ll n, ll m, ll a, ll b) {
    __int128 ans = 0;
    while (true) {
        if (a >= m) { ans += (__int128)(n - 1) * n * (a / m) / 2; a %= m; }
        if (b >= m) { ans += (__int128)n * (b / m); b %= m; }
        __int128 y = (__int128)a * n + b;
        if (y < m) break;
        n = (ll)(y / m);
        b = (ll)(y % m);
        swap(m, a);
    }
    return (ll)ans;
}

ll prefix_sum(ll L, ll A, ll B) {
    if (L <= 0) return 0;
    if (A == 0 || B == 1) return 0;
    __int128 raw = (__int128)A * L * (L + 1) / 2;
    ll f = floor_sum(L, B, A, A);
    return (ll)(raw - (__int128)B * f);
}

ll interval_sum(const Node &u) {
    ll len = u.r - u.l + 1;
    if (u.A == 0 || u.B == 1) return 0;
    return prefix_sum(u.d + len - 1, u.A, u.B) - prefix_sum(u.d - 1, u.A, u.B);
}

int main() {
    ll N, Q;
    scanf("%lld %lld", &N, &Q);
    mp[1] = Node{1, N, 0, 1, 1};
    while (Q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            ll L, R, A, B;
            scanf("%lld %lld %lld %lld", &L, &R, &A, &B);
            split(R + 1);
            split(L);
            mp.erase(mp.find(L), split(R + 1));
            mp[L] = Node{L, R, A, B, 1};
        } else {
            ll L, R;
            scanf("%lld %lld", &L, &R);
            split(R + 1);
            split(L);
            ll ans = 0;
            for (auto it = mp.find(L); it != split(R + 1); ++it) {
                ans += interval_sum(it->second);
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
// Time: O(Q log Q), Memory: O(Q)
