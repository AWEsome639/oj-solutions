#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Op { int type, x; ll y; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    if (!(cin >> Q)) return 0;
    int maxNodes = Q + 2;
    vector<int> parent(maxNodes, 0);
    vector<vector<int>> children(maxNodes);
    vector<Op> ops;
    ops.reserve(Q);
    int tot = 1;
    for (int i = 0; i < Q; ++i) {
        int t;
        cin >> t;
        if (t == 1) {
            int x; ll y;
            cin >> x >> y;
            ++tot;
            parent[tot] = x;
            children[x].push_back(tot);
            ops.push_back({1, tot, y});
        } else {
            int x;
            cin >> x;
            ops.push_back({2, x, 0});
        }
    }
    vector<int> sz(tot + 1, 1), heavy(tot + 1, -1);
    for (int v = tot; v >= 2; --v) {
        int p = parent[v];
        sz[p] += sz[v];
        if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
    }
    vector<int> head(tot + 1, 0);
    head[1] = 1;
    for (int v = 2; v <= tot; ++v) {
        if (heavy[parent[v]] == v) head[v] = head[parent[v]];
        else head[v] = v;
    }
    vector<int> tin(tot + 1, 0), tout(tot + 1, 0);
    vector<int> stNode, stIdx;
    stNode.reserve(tot); stIdx.reserve(tot);
    int timer = 0;
    stNode.push_back(1); stIdx.push_back(0);
    tin[1] = timer++;
    while (!stNode.empty()) {
        int v = stNode.back();
        int &idx = stIdx.back();
        if (idx < (int)children[v].size()) {
            int u = children[v][idx++];
            tin[u] = timer++;
            stNode.push_back(u);
            stIdx.push_back(0);
        } else {
            tout[v] = timer - 1;
            stNode.pop_back();
            stIdx.pop_back();
        }
    }
    vector<ll> bit(tot + 1, 0);
    auto bitAdd = [&](int p0, ll val) {
        for (int i = p0 + 1; i <= tot; i += i & -i) bit[i] += val;
    };
    auto bitSum = [&](int k) { // [0,k)
        ll s = 0;
        for (int i = k; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    auto subSum = [&](int v) { return bitSum(tout[v] + 1) - bitSum(tin[v]); };
    vector<char> exists(tot + 1, 0);
    exists[1] = 1;
    vector<ll> lightVal(tot + 1, 0);
    vector<priority_queue<pair<ll, int>>> heaps(tot + 1);
    string out;
    out.reserve(Q * 3);
    for (const Op &op : ops) {
        if (op.type == 1) {
            int v = op.x;
            ll Y = op.y;
            exists[v] = 1;
            bitAdd(tin[v], Y);
            int u = v;
            while (u != 0) {
                int h = head[u];
                if (h != 1) {
                    lightVal[h] += Y;
                    heaps[parent[h]].push({lightVal[h], h});
                }
                u = parent[h];
            }
        } else {
            int X = op.x;
            ll ans = 0;
            int hc = heavy[X];
            if (hc != -1 && exists[hc]) ans = max(ans, subSum(hc));
            auto &pq = heaps[X];
            while (!pq.empty() && pq.top().first != lightVal[pq.top().second]) pq.pop();
            if (!pq.empty()) ans = max(ans, pq.top().first);
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
