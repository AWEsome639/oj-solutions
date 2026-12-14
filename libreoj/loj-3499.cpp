#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, m;
vector<ll> a, b, prefMin, prefMax, sufMin, sufMax;
vector<ll> vals;

bool check(ll W) {
    int p = 0, q = 0;
    for (int vi = 0; vi < (int)vals.size(); vi++) {
        ll L = vals[vi];
        ll R = L + W;
        while (p < n && a[p] < L) p++;
        while (q < n && a[q] <= R) q++;
        int forced = p + n - q;
        if (forced <= m) {
            bool ok = true;
            if (p > 0 && (prefMax[p - 1] > R || prefMin[p - 1] < L)) ok = false;
            if (q < n && (sufMax[q] > R || sufMin[q] < L)) ok = false;
            if (ok) return true;
        }
    }
    return false;
}

int main() {
    scanf("%d %d", &n, &m);
    a.resize(n); b.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &b[i]);
    vals = a;
    for (int i = 0; i < n; i++) vals.push_back(b[i]);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    prefMin.resize(n); prefMax.resize(n);
    sufMin.resize(n); sufMax.resize(n);
    prefMin[0] = prefMax[0] = b[0];
    for (int i = 1; i < n; i++) {
        prefMin[i] = min(prefMin[i - 1], b[i]);
        prefMax[i] = max(prefMax[i - 1], b[i]);
    }
    sufMin[n - 1] = sufMax[n - 1] = b[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        sufMin[i] = min(sufMin[i + 1], b[i]);
        sufMax[i] = max(sufMax[i + 1], b[i]);
    }

    ll lo = 0, hi = 1000000000LL;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
// Time: O(n log n log V), Memory: O(n)
