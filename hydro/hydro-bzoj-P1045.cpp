#include <bits/stdc++.h>
// Candy Distribution Problem
// n kids in a circle, each has a_i candies
// Each can only pass candies to left/right neighbor, cost 1 per candy per pass
// Find minimal total cost to make all have equal candies

using namespace std;
typedef long long ll;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    ll sum = 0;
    for(int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        sum += a[i];
    }
    ll avg = sum / n;
    vector<ll> diff(n);
    for(int i = 0; i < n; ++i) {
        diff[i] = a[i] - avg;
    }
    vector<ll> pre(n);
    pre[0] = diff[0];
    for(int i = 1; i < n; ++i) {
        pre[i] = pre[i-1] + diff[i];
    }
    // The minimal cost is sum of abs(pre[i] - median)
    vector<ll> pre2 = pre;
    nth_element(pre2.begin(), pre2.begin() + n/2, pre2.end());
    ll median = pre2[n/2];
    ll ans = 0;
    for(int i = 0; i < n; ++i) {
        ans += abs(pre[i] - median);
    }
    printf("%lld\n", ans);
    return 0;
}
