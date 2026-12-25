#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Segs {
    vector<ll> startV, endK, aux;
    void add(ll start, ll end, ll a) { startV.push_back(start); endK.push_back(end); aux.push_back(a); }
    ll count(ll D) const {
        if (startV.empty()) return 0;
        int idx = (int)(upper_bound(startV.begin(), startV.end(), D) - startV.begin()) - 1;
        if (idx < 0) return 0;
        ll val = D - aux[idx];
        if (val > endK[idx]) val = endK[idx];
        return val;
    }
};
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<ll> X(N);
    for (int i = 0; i < N; i++) scanf("%lld", &X[i]);
    ll S = 0, R = 0, B = 0;
    Segs segR, segB;
    for (int j = 0; j < Q; j++) {
        ll w;
        scanf("%lld", &w);
        S += w;
        if (S > R) {
            ll old = R; R = S;
            segR.add(old + 1 + B, R, B);
        }
        if (-S > B) {
            ll old = B; B = -S;
            segB.add(old + 1 + R, B, R);
        }
    }
    vector<ll> ans(N, 0);
    if (N == 1) {
        ans[0] = B + R;
    } else {
        for (int i = 0; i + 1 < N; i++) {
            ll D = X[i + 1] - X[i];
            ll left = segR.count(D);
            ll right = segB.count(D);
            ans[i] += left;
            ans[i + 1] += right;
        }
        ans[0] += B;
        ans[N - 1] += R;
    }
    string out;
    for (int i = 0; i < N; i++) { out += to_string(ans[i]); out += '\n'; }
    fputs(out.c_str(), stdout);
    return 0;
}
