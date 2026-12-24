#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static inline ull sm(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
struct H { ull a, b; };
static inline bool operator<(const H &x, const H &y) { return x.a != y.a ? x.a < y.a : x.b < y.b; }
static H combine(vector<H> ch) {
    sort(ch.begin(), ch.end());
    ull a = 0xa4093822299f31d0ULL ^ ((ull)ch.size() * 0x9e3779b97f4a7c15ULL);
    ull b = 0x082efa98ec4e6c89ULL ^ ((ull)ch.size() * 0xc2b2ae3d27d4eb4fULL);
    for (const H &h : ch) {
        a = sm(a ^ h.a ^ 0x452821e638d01377ULL);
        b = sm(b ^ h.b ^ 0xbe5466cf34e90c6cULL);
    }
    return {a, b};
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<vector<int>> adj(N);
        for (int i = 0; i < N - 1; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        if (N == 1) { out += "1\n"; continue; }
        vector<int> leaves;
        for (int i = 0; i < N; ++i) if (adj[i].size() == 1) leaves.push_back(i);
        set<pair<ull, ull>> shapes;
        int n2 = N - 1;
        for (int r : leaves) {
            int start = (r == 0 ? 1 : 0);
            vector<int> parent(N, -2), order;
            order.reserve(n2);
            order.push_back(start);
            parent[start] = -1;
            for (size_t i = 0; i < order.size(); ++i) {
                int v = order[i];
                for (int u : adj[v]) {
                    if (u == r || u == parent[v]) continue;
                    parent[u] = v;
                    order.push_back(u);
                }
            }
            vector<int> sz(N, 0);
            for (int i = (int)order.size() - 1; i >= 0; --i) {
                int v = order[i];
                sz[v]++;
                if (parent[v] >= 0) sz[parent[v]] += sz[v];
            }
            vector<int> centers;
            centers.reserve(2);
            for (int v : order) {
                int mx = n2 - sz[v];
                for (int u : adj[v]) {
                    if (u != r && parent[u] == v && sz[u] > mx) mx = sz[u];
                }
                if (mx * 2 <= n2) centers.push_back(v);
            }
            auto rooted = [&](int root, int blocked) -> H {
                vector<int> par(N, -2), ord;
                ord.reserve(n2);
                ord.push_back(root);
                par[root] = blocked;
                for (size_t i = 0; i < ord.size(); ++i) {
                    int v = ord[i];
                    for (int u : adj[v]) {
                        if (u == r || u == par[v]) continue;
                        par[u] = v;
                        ord.push_back(u);
                    }
                }
                vector<H> hv(N);
                for (int i = (int)ord.size() - 1; i >= 0; --i) {
                    int v = ord[i];
                    vector<H> ch;
                    ch.reserve(adj[v].size());
                    for (int u : adj[v]) {
                        if (u != r && par[u] == v) ch.push_back(hv[u]);
                    }
                    hv[v] = combine(std::move(ch));
                }
                return hv[root];
            };
            pair<ull, ull> key;
            if (centers.size() == 1) {
                H h = rooted(centers[0], -1);
                key = {sm(h.a ^ 0x9e3779b97f4a7c15ULL), sm(h.b ^ 0xd1b54a32d192ed03ULL)};
            } else {
                H h1 = rooted(centers[0], centers[1]);
                H h2 = rooted(centers[1], centers[0]);
                if (h2 < h1) swap(h1, h2);
                key = {
                    sm(h1.a + 0x94d049bb133111ebULL) ^ sm(h2.a + 0xbf58476d1ce4e5b9ULL),
                    sm(h1.b + 0x2545f4914f6cdd1dULL) ^ sm(h2.b + 0x369dea0f31a53f85ULL)
                };
            }
            shapes.insert(key);
        }
        out += to_string(shapes.size());
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
