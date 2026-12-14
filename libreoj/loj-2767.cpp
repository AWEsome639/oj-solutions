#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<int> a;
int cnt0[31], cnt1[31];

int highbit(int x) {
    for (int b = 30; b >= 0; b--) if ((x >> b) & 1) return b;
    return -1;
}
void add_pair(int x, int y, int delta) {
    if (x == y) return;
    int t = highbit(x ^ y);
    int val = (x >> t) & 1;
    if (val == 0) cnt0[t] += delta; else cnt1[t] += delta;
}
long long answer() {
    for (int b = 0; b <= 30; b++)
        if (cnt0[b] > 0 && cnt1[b] > 0) return -1;
    long long ans = 0;
    for (int b = 0; b <= 30; b++)
        if (cnt1[b] > 0) ans |= 1LL << b;
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    a.resize(n + 2);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) add_pair(a[i], a[i+1], 1);
    cout << answer() << "\n";
    cin >> q;
    while (q--) {
        int p, v; cin >> p >> v;
        if (p > 1) add_pair(a[p-1], a[p], -1);
        if (p < n) add_pair(a[p], a[p+1], -1);
        a[p] = v;
        if (p > 1) add_pair(a[p-1], a[p], 1);
        if (p < n) add_pair(a[p], a[p+1], 1);
        cout << answer() << "\n";
    }
    return 0;
}
// Time: O(n + q), Memory: O(n)
