#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll isqrt(ll v) {
    ll s = (ll)sqrtl((long double)v);
    while ((s + 1) * (s + 1) <= v) ++s;
    while (s * s > v) --s;
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    int K;
    cin >> K;
    vector<ll> X(K), Y(K), R(K);
    for (int i = 0; i < K; ++i) cin >> X[i] >> Y[i] >> R[i];

    ll loss = 0;
    for (int x = 1; x <= N; ++x) {
        vector<pair<int, int>> ev;
        for (int i = 0; i < K; ++i) {
            ll dx = (ll)abs(x - X[i]);
            if (dx > R[i]) continue;
            ll d2 = R[i] * R[i] - dx * dx;
            ll s = isqrt(d2);
            int L = (int)max(1LL, Y[i] - s);
            int Rr = (int)min((ll)M, Y[i] + s);
            ev.push_back({L, i + 1});
            ev.push_back({Rr + 1, -(i + 1)});
        }
        if (ev.empty()) continue;
        sort(ev.begin(), ev.end());
        vector<int> cnt(K + 1, 0);
        int cur = 0;
        int i = 0;
        while (i < (int)ev.size()) {
            int pos = ev[i].first;
            while (i < (int)ev.size() && ev[i].first == pos) {
                int d = ev[i].second;
                if (d > 0) { cnt[d]++; if (d > cur) cur = d; }
                else { cnt[-d]--; while (cur > 0 && cnt[cur] == 0) --cur; }
                ++i;
            }
            if (cur > 0 && i < (int)ev.size()) {
                loss += (ll)cur * (ev[i].first - pos);
            }
        }
    }
    ll base = (ll)K * N * M;
    cout << base - loss << '\n';
    return 0;
}
// Time: O(N K log K), Memory: O(K)
