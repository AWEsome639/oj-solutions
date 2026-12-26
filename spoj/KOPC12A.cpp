#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> h(n), c(n);
        for (int i = 0; i < n; i++) scanf("%lld", &h[i]);
        for (int i = 0; i < n; i++) scanf("%lld", &c[i]);
        vector<pair<ll, ll> > v(n);
        ll totalC = 0;
        for (int i = 0; i < n; i++) {
            v[i] = make_pair(h[i], c[i]);
            totalC += c[i];
        }
        if (totalC == 0) { out += "0\n"; continue; }
        sort(v.begin(), v.end());
        ll cum = 0;
        ll k = v[0].first;
        for (int i = 0; i < n; i++) {
            cum += v[i].second;
            if (cum * 2 >= totalC) { k = v[i].first; break; }
        }
        ll cost = 0;
        for (int i = 0; i < n; i++) {
            ll diff = h[i] - k;
            if (diff < 0) diff = -diff;
            cost += c[i] * diff;
        }
        out += to_string(cost);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
