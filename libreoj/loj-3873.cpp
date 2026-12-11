#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    map<long long, pair<int, int> > g;
    for (int i = 0; i < n; i++) {
        int r, w;
        long long t;
        cin >> r >> w >> t;
        pair<int, int> &p = g[t - w];
        if (r == 1) p.first++;
        else p.second++;
    }
    long long ans = 0;
    for (map<long long, pair<int, int> >::iterator it = g.begin(); it != g.end(); ++it) {
        long long a = it->second.first, b = it->second.second;
        ans += (a < b ? a : b);
    }
    cout << ans << "\n";
    return 0;
}
