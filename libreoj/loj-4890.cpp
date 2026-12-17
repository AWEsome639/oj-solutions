#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct DSU {
    vector<int> fa;
    DSU(int n) : fa(n) { for (int i = 0; i < n; i++) fa[i] = i; }
    int find(int x) {
        int r = x;
        while (fa[r] != r) r = fa[r];
        while (fa[x] != r) { int y = fa[x]; fa[x] = r; x = y; }
        return r;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a != b) fa[a] = b;
    }
};

static inline long long cellKey(int cx, int cy) {
    return ((long long)cx << 32) ^ (long long)(unsigned int)cy;
}

int main() {
    int n;
    ll r;
    if (scanf("%d %lld", &n, &r) != 2) return 0;
    vector<ll> X(n), Y(n);
    unordered_map<long long, vector<int> > mp;
    mp.reserve((size_t)n * 2);
    mp.max_load_factor(0.7f);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &X[i], &Y[i]);
        int cx = (int)(2 * X[i] / r);
        int cy = (int)(2 * Y[i] / r);
        mp[cellKey(cx, cy)].push_back(i);
    }
    ll r2 = r * r;
    DSU dsu(2 * n);
    vector<char> bad(n, 0);
    vector<int> ids;
    for (unordered_map<long long, vector<int> >::iterator it = mp.begin(); it != mp.end(); ++it) {
        long long k = it->first;
        int cx = (int)(k >> 32);
        int cy = (int)(k & 0xffffffffLL);
        const vector<int> &id = it->second;
        if (id.size() >= 3) {
            for (size_t a = 0; a < id.size(); a++) {
                int v = id[a];
                bad[v] = 1;
                dsu.unite(v, v + n);
            }
            continue;
        }
        if (id.size() == 2) {
            int p = id[0], q = id[1];
            ll dx = X[p] - X[q], dy = Y[p] - Y[q];
            if (dx * dx + dy * dy <= r2) {
                dsu.unite(p, q + n);
                dsu.unite(p + n, q);
            }
        }
        for (int ox = -2; ox <= 2; ox++) {
            for (int oy = -2; oy <= 2; oy++) {
                if (ox == 0 && oy == 0) continue;
                int nx = cx + ox, ny = cy + oy;
                if (nx < 0 || ny < 0) continue;
                unordered_map<long long, vector<int> >::iterator jt = mp.find(cellKey(nx, ny));
                if (jt == mp.end()) continue;
                const vector<int> &nid = jt->second;
                for (size_t a = 0; a < id.size(); a++) {
                    int p = id[a];
                    for (size_t b = 0; b < nid.size(); b++) {
                        int q = nid[b];
                        ll dx = X[p] - X[q], dy = Y[p] - Y[q];
                        if (dx * dx + dy * dy <= r2) {
                            dsu.unite(p, q + n);
                            dsu.unite(p + n, q);
                        }
                    }
                }
            }
        }
    }
    string ans(n, '0');
    for (int i = 0; i < n; i++) {
        if (bad[i] || dsu.find(i) == dsu.find(i + n)) ans[i] = '1';
    }
    printf("%s\n", ans.c_str());
    return 0;
}
