#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC207 C: intervals have integer endpoints and may be open/closed.
// Scale each endpoint by 2: start = 2*l (+1 if left endpoint open),
// end = 2*r (-1 if right endpoint open). Two original intervals intersect
// iff the scaled closed integer intervals [start,end] intersect, i.e.
// max(start_i,start_j) <= min(end_i,end_j). Exact integer arithmetic only.
// t=1:[l,r], t=2:[l,r), t=3:(l,r], t=4:(l,r).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> L(N), R(N);
    for (int i = 0; i < N; ++i) {
        int t; ll l, r;
        cin >> t >> l >> r;
        ll s = 2 * l, e = 2 * r;
        if (t == 2 || t == 4) --e;
        if (t == 3 || t == 4) ++s;
        L[i] = s;
        R[i] = e;
    }
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            ll lo = max(L[i], L[j]);
            ll hi = min(R[i], R[j]);
            if (lo <= hi) ++ans;
        }
    }
    cout << ans << '\n';
    return 0;
}
