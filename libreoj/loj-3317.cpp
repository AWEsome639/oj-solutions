#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll floor_div(ll a, ll b) {
    ll q = a / b, r = a % b;
    if (r < 0) q--;
    return q;
}
ll ceil_div(ll a, ll b) { return -floor_div(-a, b); }

int main() {
    int N;
    scanf("%d", &N);
    ll L, R, Y;
    scanf("%lld %lld %lld", &L, &R, &Y);
    vector<pair<ll,int>> ev;
    for (int i = 0; i < N; i++) {
        ll x, v, h;
        scanf("%lld %lld %lld", &x, &v, &h);
        ll den = v;
        ll lo = floor_div(x * den - Y * h, den) + 1;
        ll hi = ceil_div(x * den + Y * h, den) - 1;
        lo = max(lo, L); hi = min(hi, R);
        if (lo > hi) continue;
        ev.push_back({lo, 1});
        ev.push_back({hi + 1, -1});
    }
    sort(ev.begin(), ev.end());
    vector<ll> hist(N + 2, 0);
    int cur = 0;
    ll prev = L;
    for (size_t i = 0; i < ev.size(); ) {
        ll pos = ev[i].first;
        if (pos > prev && prev <= R) {
            ll right = min(pos - 1, R);
            if (right >= prev) hist[cur] += right - prev + 1;
        }
        int delta = 0;
        while (i < ev.size() && ev[i].first == pos) { delta += ev[i].second; i++; }
        cur += delta;
        prev = pos;
    }
    if (prev <= R) hist[cur] += R - prev + 1;

    ll acc = 0;
    for (int i = 0; i <= N; i++) {
        acc += hist[i];
        printf("%lld\n", acc);
    }
    return 0;
}
// Time: O(N log N), Memory: O(N)
