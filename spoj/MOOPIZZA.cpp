#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
struct HopcroftKarp {
    int nL, nR;
    vector<vector<int> > adj;
    vector<int> matchL, matchR, dist;
    HopcroftKarp(int L, int R) : nL(L), nR(R), adj(L), matchL(L, -1), matchR(R, -1), dist(L) {}
    bool bfs() {
        queue<int> q;
        bool found = false;
        for (int u = 0; u < nL; u++) {
            if (matchL[u] == -1) { dist[u] = 0; q.push(u); }
            else dist[u] = -1;
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int u2 = matchR[v];
                if (u2 == -1) found = true;
                else if (dist[u2] == -1) { dist[u2] = dist[u] + 1; q.push(u2); }
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : adj[u]) {
            int u2 = matchR[v];
            if (u2 == -1 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }
    int maxMatching() {
        int res = 0;
        while (bfs()) {
            for (int u = 0; u < nL; u++) {
                if (matchL[u] == -1 && dfs(u)) res++;
            }
        }
        return res;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int C, T, K;
    if (!(cin >> C >> T >> K)) return 0;
    vector<u32> masks(C, 0);
    for (int i = 0; i < C; i++) {
        int cnt;
        cin >> cnt;
        u32 m = 0;
        for (int j = 0; j < cnt; j++) {
            int x;
            cin >> x;
            m |= (1u << (x - 1));
        }
        masks[i] = m;
    }
    long long comb[31][31];
    for (int i = 0; i <= 30; i++) {
        comb[i][0] = comb[i][i] = 1;
        for (int j = 1; j < i; j++) {
            comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
            if (comb[i][j] > 2000000000LL) comb[i][j] = 2000000000LL;
        }
    }
    struct CalfInfo { int cnt; vector<int> pos; bool large; };
    vector<CalfInfo> info(C);
    vector<int> smallIds;
    vector<int> largeIds;
    for (int i = 0; i < C; i++) {
        int cnt = 0;
        for (int t = 0; t < T; t++) if (masks[i] & (1u << t)) { info[i].pos.push_back(t); cnt++; }
        long long ways = (cnt >= K) ? comb[cnt][K] : 0;
        info[i].cnt = cnt;
        if (ways >= C) {
            info[i].large = true;
            largeIds.push_back(i);
        } else {
            info[i].large = false;
            smallIds.push_back(i);
        }
    }
    // Build explicit graph for small calves: generator of K-combinations
    // Enumerate right subsets lazily via map
    unordered_map<u32, int> rightId;
    rightId.reserve(1 << 16);
    vector<u32> rightMasks;
    vector<vector<int> > smallAdj(smallIds.size());
    int limit = C - 1; // small has ways <= C-1
    for (size_t si = 0; si < smallIds.size(); si++) {
        int id = smallIds[si];
        const vector<int> &pos = info[id].pos;
        int L = (int)pos.size();
        if (L < K) continue;
        vector<int> chosen(K);
        function<void(int,int)> gen = [&](int start, int depth) {
            if (depth == K) {
                u32 mask = 0;
                for (int j = 0; j < K; j++) mask |= (1u << pos[chosen[j]]);
                auto it = rightId.find(mask);
                int rid;
                if (it == rightId.end()) {
                    rid = (int)rightMasks.size();
                    rightId[mask] = rid;
                    rightMasks.push_back(mask);
                } else rid = it->second;
                smallAdj[si].push_back(rid);
                return;
            }
            int need = K - depth;
            for (int j = start; j + need <= L; j++) {
                chosen[depth] = j;
                gen(j + 1, depth + 1);
            }
        };
        gen(0, 0);
    }
    HopcroftKarp hk((int)smallIds.size(), (int)rightMasks.size());
    hk.adj = smallAdj;
    int matchedSmall = hk.maxMatching();
    // Mark used subsets
    unordered_set<u32> used;
    used.reserve(rightMasks.size() * 2 + C * 2 + 16);
    for (int rid = 0; rid < (int)rightMasks.size(); rid++) {
        if (hk.matchR[rid] != -1) used.insert(rightMasks[rid]);
    }
    int ans = matchedSmall;
    // Assign all large calves: each has >= C candidate subsets, and fewer than C are used
    for (int id : largeIds) {
        const vector<int> &pos = info[id].pos;
        int L = (int)pos.size();
        vector<int> chosen(K);
        u32 found = 0;
        bool got = false;
        function<void(int,int)> gen = [&](int start, int depth) -> void {
            if (got) return;
            if (depth == K) {
                u32 mask = 0;
                for (int j = 0; j < K; j++) mask |= (1u << pos[chosen[j]]);
                if (used.find(mask) == used.end()) { found = mask; got = true; }
                return;
            }
            int need = K - depth;
            for (int j = start; j + need <= L && !got; j++) {
                chosen[depth] = j;
                gen(j + 1, depth + 1);
            }
        };
        gen(0, 0);
        if (got) {
            used.insert(found);
            ans++;
        }
    }
    cout << ans << '\n';
    return 0;
}
