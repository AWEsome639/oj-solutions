#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MAXN = 200005;

struct Item {
    ll val;
    int id;
    bool operator<(const Item &rhs) const { return val < rhs.val; }
};

int n, m, qcnt;
ll a[MAXN], s[MAXN], c[MAXN], x[MAXN];
ll used[MAXN];
bool vis[MAXN];
vector<int> v[MAXN];
ll res[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> qcnt;
    vector<ll> queries(qcnt);
    int R = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> s[i] >> c[i] >> x[i];
    }
    for (int i = 0; i < qcnt; ++i) {
        cin >> queries[i];
        R = max(R, (int)queries[i]);
    }
    for (int i = 1; i <= n; ++i) {
        int d;
        if (x[i] == 0) d = R;
        else d = min(R, (int)((c[i] + x[i] - 1) / x[i]));
        if (d < 1) d = 1;
        v[d].push_back(i);
    }

    priority_queue<Item> q;
    vector<Item> st;
    for (int i = R; i >= 1; --i) {
        for (int j : v[i]) q.push({a[j] + s[j], j});
        if (q.empty()) continue;
        for (int j = m; j > 0 && !q.empty();) {
            Item it = q.top(); q.pop();
            if (!vis[it.id]) {
                vis[it.id] = true;
                res[R] += it.val;
                used[it.id]++;
                j--;
                if (c[it.id] > 1) q.push({a[it.id], it.id});
            } else {
                ll avail = c[it.id] - used[it.id] - (ll)(i - 1) * x[it.id];
                if (avail < 0) avail = 0;
                ll rr = min((ll)j, avail);
                res[R] += rr * it.val;
                used[it.id] += rr;
                j -= (int)rr;
                if (used[it.id] != c[it.id]) st.push_back({a[it.id], it.id});
            }
        }
        for (const Item &it : st) q.push(it);
        st.clear();
    }

    while (!q.empty()) q.pop();
    ll sm = 0;
    for (int i = 1; i <= n; ++i) sm += used[i];
    for (int i = 1; i <= n; ++i) {
        if (used[i] == 1) q.push({-s[i] - a[i], i});
        else if (used[i] > 1) q.push({-a[i], i});
    }
    for (int i = R - 1; i >= 1; --i) {
        res[i] = res[i + 1];
        while (sm > (ll)i * m && !q.empty()) {
            Item it = q.top(); q.pop();
            it.val = -it.val;
            if (used[it.id] > 1) {
                ll rr = min(sm - (ll)i * m, used[it.id] - 1);
                used[it.id] -= rr;
                sm -= rr;
                res[i] -= rr * it.val;
                if (used[it.id] == 1) q.push({-a[it.id] - s[it.id], it.id});
                else q.push({-a[it.id], it.id});
            } else {
                sm--;
                used[it.id]--;
                res[i] -= it.val;
            }
        }
    }

    for (int i = 0; i < qcnt; ++i) {
        cout << res[queries[i]] << '\n';
    }
    return 0;
}
