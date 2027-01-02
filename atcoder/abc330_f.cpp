#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
vector<ll> px, py;
vector<int> lbx, ubx, lby, uby;

ll costOne(const vector<ll> &a, const vector<ll> &p, const vector<int> &lb, const vector<int> &ubSame, ll s) {
    ll best = LLONG_MAX;
    int R = 0;
    for (int i = 0; i < n; i++) {
        if (R < i) R = i;
        while (R + 1 < n && a[R + 1] <= a[i] + s) R++;
        ll L = a[i];
        ll c = (ll)lb[i] * L - p[lb[i]] + (p[n] - p[R + 1]) - (ll)(n - R - 1) * (L + s);
        if (c < best) best = c;
    }
    int k = 0;
    for (int i = 0; i < n; i++) {
        ll L = a[i] - s;
        while (k < n && a[k] < L) k++;
        int rr = ubSame[i];
        ll c = (ll)k * L - p[k] + (p[n] - p[rr + 1]) - (ll)(n - rr - 1) * (L + s);
        if (c < best) best = c;
    }
    return best;
}

int main(){
    int N;
    ll K;
    scanf("%d %lld", &N, &K);
    vector<ll> X(N), Y(N);
    for (int i = 0; i < N; i++) scanf("%lld %lld", &X[i], &Y[i]);
    n = N;
    vector<ll> ax = X, ay = Y;
    sort(ax.begin(), ax.end());
    sort(ay.begin(), ay.end());
    px.assign(n + 1, 0); py.assign(n + 1, 0);
    for (int i = 0; i < n; i++) { px[i + 1] = px[i] + ax[i]; py[i + 1] = py[i] + ay[i]; }
    lbx.assign(n, 0); ubx.assign(n, 0); lby.assign(n, 0); uby.assign(n, 0);
    for (int i = 0; i < n; i++) {
        lbx[i] = (i > 0 && ax[i - 1] == ax[i]) ? lbx[i - 1] : i;
        lby[i] = (i > 0 && ay[i - 1] == ay[i]) ? lby[i - 1] : i;
    }
    for (int i = n - 1; i >= 0; i--) {
        ubx[i] = (i + 1 < n && ax[i + 1] == ax[i]) ? ubx[i + 1] : i;
        uby[i] = (i + 1 < n && ay[i + 1] == ay[i]) ? uby[i + 1] : i;
    }
    auto feasible = [&](ll s) -> bool {
        ll cx = costOne(ax, px, lbx, ubx, s);
        if (cx > K) return false;
        ll cy = costOne(ay, py, lby, uby, s);
        return cx + cy <= K;
    };
    ll lo = 0, hi = 1000000000LL;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
