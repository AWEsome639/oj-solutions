#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC224 C: count non-degenerate triangles = C(N,3) - (# collinear triples).
// For every pivot i, two other points are collinear with i iff they lie on the
// same unoriented line through i. Normalize (dx,dy) by gcd and fix the sign so
// that dx>0, or dx==0 and dy>0; then opposite directions (points on both sides
// of i) map to the SAME key. Group counts give C(c,2) collinear triples through
// i; every collinear triple is seen at each of its 3 points, so divide by 3.
static ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> X(N), Y(N);
    for (int i = 0; i < N; ++i) cin >> X[i] >> Y[i];
    ll total = 1LL * N * (N - 1) * (N - 2) / 6;
    ll collinear = 0;
    for (int i = 0; i < N; ++i) {
        map<pair<ll, ll>, int> cnt;
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            ll dx = X[j] - X[i];
            ll dy = Y[j] - Y[i];
            ll g = gcdll(dx, dy);
            dx /= g;
            dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            cnt[make_pair(dx, dy)]++;
        }
        for (map<pair<ll, ll>, int>::iterator it = cnt.begin(); it != cnt.end(); ++it) {
            ll c = it->second;
            if (c >= 2) collinear += c * (c - 1) / 2;
        }
    }
    collinear /= 3;
    cout << (total - collinear) << '\n';
    return 0;
}
