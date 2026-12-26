#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    ll m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    int l = 0;
    ll sum = 0, best = 0;
    for (int r = 0; r < n; r++) {
        sum += a[r];
        while (sum > m && l <= r) {
            sum -= a[l];
            l++;
        }
        if (sum > best) best = sum;
    }
    printf("%lld\n", best);
    return 0;
}
