#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        long long S;
        cin >> N >> S;
        vector<vector<Edge>> g(N + 1);
        for (int i = 0; i < N - 1; ++i) {
            int x, y, z;
            cin >> x >> y >> z;
            g[x].push_back({y, z});
            g[y].push_back({x, z});
        }

        // find diameter endpoints
        vector<long long> dist(N + 1, -1);
        vector<int> parent(N + 1, 0);
        // iterative DFS from 1
        stack<int> st;
        st.push(1);
        dist[1] = 0;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            for (auto &e : g[u]) {
                if (dist[e.to] == -1) {
                    dist[e.to] = dist[u] + e.w;
                    parent[e.to] = u;
                    st.push(e.to);
                }
            }
        }
        int u = 1;
        for (int i = 2; i <= N; ++i) if (dist[i] > dist[u]) u = i;

        // from u find v and parent pointers
        fill(dist.begin(), dist.end(), -1);
        fill(parent.begin(), parent.end(), 0);
        st.push(u);
        dist[u] = 0;
        while (!st.empty()) {
            int x = st.top();
            st.pop();
            for (auto &e : g[x]) {
                if (dist[e.to] == -1) {
                    dist[e.to] = dist[x] + e.w;
                    parent[e.to] = x;
                    st.push(e.to);
                }
            }
        }
        int v = u;
        for (int i = 1; i <= N; ++i) if (dist[i] > dist[v]) v = i;

        // build diameter path
        vector<int> path;
        int cur = v;
        while (cur != 0) {
            path.push_back(cur);
            if (cur == u) break;
            cur = parent[cur];
        }
        reverse(path.begin(), path.end());
        int k = (int)path.size() - 1;

        vector<long long> pos(k + 1, 0);
        for (int i = 1; i <= k; ++i) {
            // find edge weight between path[i-1] and path[i]
            int a = path[i-1], b = path[i];
            long long w = 0;
            for (auto &e : g[a]) if (e.to == b) { w = e.w; break; }
            pos[i] = pos[i-1] + w;
        }

        // mark diameter nodes
        vector<bool> isDia(N + 1, false);
        for (int x : path) isDia[x] = true;

        // compute h[i] for each diameter node in total O(N)
        vector<long long> h(k + 1, 0);
        for (int i = 0; i <= k; ++i) {
            int root = path[i];
            for (auto &e : g[root]) {
                if (isDia[e.to]) continue;
                vector<tuple<int,int,long long>> st2;
                st2.push_back({e.to, root, (long long)e.w});
                while (!st2.empty()) {
                    auto [node, par, d] = st2.back();
                    st2.pop_back();
                    if (d > h[i]) h[i] = d;
                    for (auto &ne : g[node]) {
                        if (ne.to != par && !isDia[ne.to]) {
                            st2.push_back({ne.to, node, d + ne.w});
                        }
                    }
                }
            }
        }

        // prefix max of h[i] - pos[i]
        vector<long long> pref(k + 1, LLONG_MIN);
        for (int i = 0; i <= k; ++i) {
            pref[i] = (i == 0) ? (h[i] - pos[i]) : max(pref[i-1], h[i] - pos[i]);
        }
        // suffix max of h[i] + pos[i]
        vector<long long> suff(k + 2, LLONG_MIN);
        for (int i = k; i >= 0; --i) {
            suff[i] = (i == k) ? (h[i] + pos[i]) : max(suff[i+1], h[i] + pos[i]);
        }

        auto leftOut = [&](int l) -> long long {
            if (l == 0) return 0;
            return pos[l] + pref[l-1];
        };
        auto rightOut = [&](int r) -> long long {
            if (r == k) return 0;
            return suff[r+1] - pos[r];
        };

        // high bound
        long long high = 0;
        for (int i = 0; i <= k; ++i) {
            high = max(high, h[i] + max(pos[i], pos[k] - pos[i]));
        }

        auto feasible = [&](long long X) -> bool {
            // nextBad[l] = first index >= l with h[index] > X
            vector<int> nextBad(k + 2, k + 1);
            int bad = k + 1;
            for (int i = k; i >= 0; --i) {
                if (h[i] > X) bad = i;
                nextBad[i] = bad;
            }
            // two pointer for rmax
            int r = 0;
            for (int l = 0; l <= k; ++l) {
                if (leftOut(l) > X) continue;
                if (r < l) r = l;
                while (r + 1 <= k && pos[r + 1] - pos[l] <= S) r++;
                int rmax = min(r, nextBad[l] - 1);
                if (rmax >= l && rightOut(rmax) <= X) return true;
            }
            return false;
        };

        long long lo = 0, hi = high;
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (feasible(mid)) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << "\n";
    }
    return 0;
}
