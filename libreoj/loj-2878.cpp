#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (1LL << 60);

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, T;
    cin >> n >> T;
    vector<ll> prev(n + 1, INF), cur(n + 1, INF);
    prev[0] = 0;
    for (int i = 1; i <= n; ++i) {
        ll u, v, d, e;
        cin >> u >> v >> d >> e;
        for (int j = 1; j <= n; ++j) prev[j] += (ll)j * T * 2;
        fill(cur.begin(), cur.end(), INF);
        for (int j = 0; j <= n; ++j) {
            if (j > 0) cur[j] = min(cur[j], prev[j - 1] + d + v);
            if (j + 1 <= n) cur[j] = min(cur[j], prev[j + 1] + u + e);
            cur[j] = min(cur[j], prev[j] + u + v);
            if (j > 0) cur[j] = min(cur[j], prev[j] + d + e);
        }
        for (int j = 1; j <= n; ++j)
            cur[j] = min(cur[j], cur[j - 1] + d + v);
        for (int j = n - 1; j >= 1; --j)
            cur[j] = min(cur[j], cur[j + 1] + u + e);
        prev.swap(cur);
    }
    cout << prev[0] + (ll)(n + 1) * T << '\n';
    return 0;
}
// Time: O(N^2), Memory: O(N)
