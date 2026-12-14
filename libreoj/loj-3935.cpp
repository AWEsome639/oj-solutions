#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
int N, Q;
vector<ll> rates;
ll dist[19][19];
ll maskDeriv[1 << 18];
ll dp[18][1 << 18];
vector<pair<ll, ll> > hull[18];
vector<ll> hull_pt;

const ll INF = 1e9 + 1;
const ll INF2 = 2e18;

ll go(int now, int rem) {
    if (rem == 0) return 0LL;
    if (dp[now][rem] <= 0LL) return dp[now][rem];
    ll ret = -INF2;
    for (int i = 0; i < N; ++i) {
        if ((rem & (1 << i)) != 0) {
            ret = max(ret, go(i, rem - (1 << i)) - maskDeriv[rem] * dist[i][now]);
        }
    }
    dp[now][rem] = ret;
    return ret;
}

ll overcome(pair<ll, ll> a, pair<ll, ll> b) {
    ll slopeDif = a.first - b.first;
    ll addDif = b.second - a.second;
    ll addOne = ((addDif % slopeDif) != 0) ? 1 : 0;
    return addDif / slopeDif + addOne;
}

void ins(int loc, ll slope, ll add) {
    pair<ll, ll> cur = make_pair(slope, add);
    if (hull[loc].size() > 0 && hull[loc].back().first == slope && hull[loc].back().second >= add)
        return;
    while (true) {
        int sz = (int)hull[loc].size();
        if (sz == 0) break;
        pair<ll, ll> bef = hull[loc][sz - 1];
        if (bef.second <= add) { hull[loc].pop_back(); continue; }
        if (sz == 1) break;
        pair<ll, ll> grandBef = hull[loc][sz - 2];
        if (overcome(bef, grandBef) >= overcome(cur, bef)) { hull[loc].pop_back(); continue; }
        break;
    }
    hull[loc].push_back(cur);
}

ll query(int loc, ll t) {
    int sz = (int)hull[loc].size();
    while (hull_pt[loc] + 1 < sz) {
        pair<ll, ll> val1 = hull[loc][hull_pt[loc]];
        pair<ll, ll> val2 = hull[loc][hull_pt[loc] + 1];
        if (overcome(val2, val1) > t) break;
        hull_pt[loc]++;
    }
    pair<ll, ll> val = hull[loc][hull_pt[loc]];
    return t * val.first + val.second;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int m;
    cin >> N >> m;
    hull_pt.resize(N);
    for (int i = 0; i < N; ++i) {
        ll x; cin >> x;
        rates.push_back(x);
    }
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            dist[i][j] = INF;
    for (int i = 0; i < m; ++i) {
        int a, b; ll t;
        cin >> a >> b >> t;
        a--; b--;
        dist[a][b] = t;
    }
    for (int k = 0; k < N; ++k)
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    maskDeriv[0] = 0L;
    for (int mask = 1; mask < (1 << N); ++mask) {
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) != 0) {
                maskDeriv[mask] = maskDeriv[mask - (1 << i)] + rates[i];
                break;
            }
        }
    }
    for (int i = 0; i < (1 << N); ++i)
        for (int j = 0; j < N; ++j)
            dp[j][i] = 1LL;

    vector<pair<ll, pair<ll, int> > > lines;
    for (int mask = 0; mask < (1 << N); ++mask) {
        for (int j = 0; j < N; ++j) {
            if ((mask & (1 << j)) == 0) {
                lines.push_back(make_pair(maskDeriv[mask | (1 << j)], make_pair(go(j, mask), j)));
            }
        }
    }
    sort(lines.begin(), lines.end());
    for (auto x : lines) ins(x.second.second, x.first, x.second.first);

    cin >> Q;
    vector<ll> ans(Q);
    vector<pair<ll, pair<int, int> > > queries;
    for (int i = 0; i < Q; ++i) {
        ll s; int e;
        cin >> s >> e;
        e--;
        queries.push_back(make_pair(s, make_pair(e, i)));
    }
    sort(queries.begin(), queries.end());
    for (int i = 0; i < Q; ++i) {
        ll t = queries[i].first;
        int loc = queries[i].second.first;
        int id = queries[i].second.second;
        ans[id] = query(loc, t);
    }
    for (int i = 0; i < Q; ++i) cout << ans[i] << "\n";
    return 0;
}
// Time: O(2^N * N^2 + Q log Q), Memory: O(2^N * N)
