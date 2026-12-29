#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Op { char type; int i, j; ll k; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> a(n + 1);
    vector<ll> vals;
    for (int i = 1; i <= n; i++) { cin >> a[i]; vals.push_back(a[i]); }
    vector<Op> ops;
    ops.reserve(m);
    for (int t = 0; t < m; t++) {
        char c;
        cin >> c;
        if (c == 'Q') {
            int i, j; ll k;
            cin >> i >> j >> k;
            ops.push_back({c, i, j, k});
        } else {
            int i; ll v;
            cin >> i >> v;
            ops.push_back({c, i, 0, v});
            vals.push_back(v);
        }
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int B = max(1, (int)sqrt(n) + 1);
    int nb = (n + B - 1) / B;
    vector<vector<ll>> blocks(nb);
    auto rebuild = [&](int b) {
        blocks[b].clear();
        int l = b * B + 1, r = min(n, (b + 1) * B);
        for (int i = l; i <= r; i++) blocks[b].push_back(a[i]);
        sort(blocks[b].begin(), blocks[b].end());
    };
    for (int b = 0; b < nb; b++) rebuild(b);
    auto countLE = [&](int l, int r, ll x) -> int {
        int cnt = 0;
        int bl = (l - 1) / B, br = (r - 1) / B;
        if (bl == br) {
            for (int i = l; i <= r; i++) if (a[i] <= x) cnt++;
            return cnt;
        }
        int endL = min(n, (bl + 1) * B);
        for (int i = l; i <= endL; i++) if (a[i] <= x) cnt++;
        int startR = br * B + 1;
        for (int i = startR; i <= r; i++) if (a[i] <= x) cnt++;
        for (int b = bl + 1; b < br; b++)
            cnt += (int)(upper_bound(blocks[b].begin(), blocks[b].end(), x) - blocks[b].begin());
        return cnt;
    };
    for (auto &op : ops) {
        if (op.type == 'C') {
            int pos = op.i;
            a[pos] = op.k;
            rebuild((pos - 1) / B);
        } else {
            int l = op.i, r = op.j; ll k = op.k;
            int lo = 0, hi = (int)vals.size() - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (countLE(l, r, vals[mid]) >= k) hi = mid;
                else lo = mid + 1;
            }
            cout << vals[lo] << "\n";
        }
    }
    return 0;
}
