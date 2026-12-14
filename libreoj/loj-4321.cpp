#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    vector<int> inc(n), dec(n);
    inc[0] = 1;
    for (int i = 1; i < n; i++) inc[i] = (a[i] > a[i - 1]) ? inc[i - 1] + 1 : 1;
    dec[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) dec[i] = (a[i] > a[i + 1]) ? dec[i + 1] + 1 : 1;
    ll ans = 0;
    for (int i = 0; i < n; i++) ans += (ll)inc[i] * dec[i];
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
