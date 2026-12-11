#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, K;
    if (!(cin >> n >> K)) return 0;
    vector<ll> A(n), B(n);
    for (int i = 0; i < n; i++) cin >> A[i];
    for (int i = 0; i < n; i++) cin >> B[i];
    vector<ll> c(n);
    for (int i = 0; i < n; i++) c[i] = B[i] - A[i];
    sort(c.begin(), c.end());
    int w = n - K;
    if (w <= 0) { cout << 0 << "\n"; return 0; }
    vector<ll> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + c[i];
    ll best = LLONG_MAX;
    for (int lo = 0; lo + w <= n; lo++) {
        int mid = lo + w / 2;
        ll med = c[mid];
        ll leftc = med * (mid - lo) - (pre[mid] - pre[lo]);
        ll rightc = (pre[lo + w] - pre[mid + 1]) - med * (lo + w - mid - 1);
        ll tot = leftc + rightc;
        if (tot < best) best = tot;
    }
    cout << best << "\n";
    return 0;
}
