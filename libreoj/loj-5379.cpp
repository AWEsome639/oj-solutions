#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll sumAbs(vector<pair<ll, ll> > &v) {
    sort(v.begin(), v.end());
    ll res = 0, cnt = 0, sum = 0;
    size_t i = 0;
    while (i < v.size()) {
        size_t j = i;
        while (j < v.size() && v[j].first == v[i].first) j++;
        cnt = 0; sum = 0;
        for (size_t k = i; k < j; k++) {
            res += v[k].second * cnt - sum;
            sum += v[k].second;
            cnt++;
        }
        i = j;
    }
    return res;
}

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<ll, ll> > rows, cols;
    rows.reserve((size_t)n * m);
    cols.reserve((size_t)n * m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            ll c;
            cin >> c;
            rows.push_back(make_pair(c, (ll)i));
            cols.push_back(make_pair(c, (ll)j));
        }
    ll ans = sumAbs(rows) + sumAbs(cols);
    cout << ans << "\n";
    return 0;
}
