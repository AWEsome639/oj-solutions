#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n), vals;
    vals.reserve(n);
    for (int i = 0; i < n; i++) { scanf("%lld", &a[i]); vals.push_back(a[i]); }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int D = (int)vals.size();
    vector<vector<int>> pos(D);
    vector<int> idAt(n);
    for (int i = 0; i < n; i++) {
        int id = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
        idAt[i] = id;
        pos[id].push_back(i + 1);
    }
    const int B = 700;
    ll ans = 0;
    // Light values: O(m^2) boundary counting
    for (int id = 0; id < D; id++) {
        const vector<int> &q = pos[id];
        int m = (int)q.size();
        if (m > B) continue;
        for (int ia = 0; ia < m; ia++) {
            int L1 = (ia == 0 ? 1 : q[ia - 1] + 1);
            int L2 = q[ia];
            ll lenL = L2 - L1 + 1;
            for (int ib = ia; ib < m; ib++) {
                int k = ib - ia + 1;
                int Dd = 2 * k - 2;
                int R1 = q[ib];
                int R2 = (ib + 1 < m ? q[ib + 1] - 1 : n);
                // r <= L1 + Dd: all l in [L1, L2] valid
                int hi = min(R2, L1 + Dd);
                if (hi >= R1) ans += lenL * (ll)(hi - R1 + 1);
                // L1 + Dd < r <= L2 + Dd: count = L2 + Dd + 1 - r
                int lo = max(R1, L1 + Dd + 1);
                int hi2 = min(R2, L2 + Dd);
                if (hi2 >= lo) {
                    ll cnt = hi2 - lo + 1;
                    ans += cnt * (ll)(L2 + Dd + 1) - (ll)(lo + hi2) * cnt / 2;
                }
            }
        }
    }
    // Heavy values: O(n) prefix-sum scan
    vector<int> freq(2 * n + 5);
    int off = n + 2;
    for (int id = 0; id < D; id++) {
        if ((int)pos[id].size() <= B) continue;
        fill(freq.begin(), freq.end(), 0);
        int P = 0;
        freq[off] = 1;
        ll less = 0, curAns = 0;
        for (int i = 0; i < n; i++) {
            if (idAt[i] == id) {
                less += freq[P + off];
                P++;
            } else {
                P--;
                less -= freq[P + off];
            }
            curAns += less;
            freq[P + off]++;
        }
        ans += curAns;
    }
    printf("%lld\n", ans);
    return 0;
}
