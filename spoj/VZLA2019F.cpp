#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    vector<long long> sum;
    multiset<long long> ms;
    DSU(int n, const vector<long long>& v)
        : parent(n + 1), sz(n + 1, 1), sum(n + 1) {
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
            sum[i] = v[i];
            ms.insert(v[i]);
        }
    }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (sz[ra] < sz[rb]) swap(ra, rb);
        ms.erase(ms.find(sum[ra]));
        ms.erase(ms.find(sum[rb]));
        parent[rb] = ra;
        sz[ra] += sz[rb];
        sum[ra] += sum[rb];
        ms.insert(sum[ra]);
    }
    // change person p's contribution from newv to oldv inside its component
    void change(int p, long long oldv, long long newv) {
        int r = find(p);
        ms.erase(ms.find(sum[r]));
        sum[r] += oldv - newv;
        ms.insert(sum[r]);
    }
    long long best() { return *ms.rbegin(); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<long long> cur(N + 1);
    for (int i = 1; i <= N; i++) cin >> cur[i];
    vector<int> eu(M + 1), ev(M + 1);
    for (int k = 1; k <= M; k++) cin >> eu[k] >> ev[k];
    int Q;
    cin >> Q;
    struct Ev { int type, a; long long oldv; };
    vector<Ev> evs(Q + 1);
    vector<char> deleted(M + 1, 0);
    for (int i = 1; i <= Q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            cin >> k;
            deleted[k] = 1;
            evs[i] = {1, k, 0};
        } else {
            int p;
            long long x;
            cin >> p >> x;
            evs[i] = {2, p, cur[p]};
            cur[p] = x;
        }
    }
    DSU dsu(N, cur);
    for (int k = 1; k <= M; k++)
        if (!deleted[k]) dsu.unite(eu[k], ev[k]);
    vector<long long> ans(Q + 1);
    for (int i = Q; i >= 1; i--) {
        ans[i] = dsu.best();
        if (evs[i].type == 1) {
            dsu.unite(eu[evs[i].a], ev[evs[i].a]);
        } else {
            int p = evs[i].a;
            long long oldv = evs[i].oldv;
            dsu.change(p, oldv, cur[p]);
            cur[p] = oldv;
        }
    }
    for (int i = 1; i <= Q; i++) cout << ans[i] << '\n';
    return 0;
}
