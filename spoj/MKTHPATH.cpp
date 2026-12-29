#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 60);
struct Path {
    ll cost;
    string nodes; // bytes 1..50
};
struct CmpPath {
    bool operator()(const Path &A, const Path &B) const {
        if (A.cost != B.cost) return A.cost > B.cost;
        return A.nodes > B.nodes;
    }
};
struct TrieNode {
    int child[51];
    unsigned long long nextMask;
    TrieNode() : nextMask(0) { memset(child, -1, sizeof(child)); }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, k, a, b;
    while (cin >> n >> m >> k >> a >> b) {
        if (n == 0 && m == 0 && k == 0 && a == 0 && b == 0) break;
        static ll W[55][55];
        for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) W[i][j] = INF;
        vector<pair<int,ll> > revAdj[55];
        for (int i = 0; i < m; i++) {
            int x, y; ll d;
            cin >> x >> y >> d;
            if (d < W[x][y]) W[x][y] = d;
        }
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (W[i][j] < INF) revAdj[j].push_back(make_pair(i, W[i][j]));
        static bool bannedNode[55];
        auto shortestLex = [&](int src, int dst, unsigned long long forbidMask, string &outPath, ll &outCost) -> bool {
            if (bannedNode[src] || bannedNode[dst]) return false;
            ll dist[55]; unsigned char used[55]; unsigned char bestNext[55];
            for (int i = 0; i <= n; i++) { dist[i] = INF; used[i] = 0; bestNext[i] = 0; }
            dist[dst] = 0;
            for (int it = 0; it < n; it++) {
                int u = -1;
                ll bestD = INF;
                for (int v = 1; v <= n; v++) {
                    if (bannedNode[v] || used[v]) continue;
                    if (dist[v] < bestD) { bestD = dist[v]; u = v; }
                }
                if (u == -1 || u == src) { if (u == src) used[u] = 1; break; }
                used[u] = 1;
                const vector<pair<int,ll> > &pre = revAdj[u];
                for (size_t e = 0; e < pre.size(); e++) {
                    int p = pre[e].first;
                    ll w = pre[e].second;
                    if (bannedNode[p] || used[p]) continue;
                    if (p == src && ((forbidMask >> u) & 1ULL)) continue;
                    ll nd = dist[u] + w;
                    if (nd < dist[p]) { dist[p] = nd; bestNext[p] = (unsigned char)u; }
                    else if (nd == dist[p] && u < (int)bestNext[p]) bestNext[p] = (unsigned char)u;
                }
            }
            if (dist[src] == INF) return false;
            outPath.clear();
            int cur = src;
            outPath.push_back((char)cur);
            while (cur != dst) {
                int nxt = bestNext[cur];
                if (nxt == 0) return false;
                outPath.push_back((char)nxt);
                cur = nxt;
            }
            outCost = dist[src];
            return true;
        };
        memset(bannedNode, 0, sizeof(bannedNode));
        string firstPath;
        ll firstCost;
        if (!shortestLex(a, b, 0ULL, firstPath, firstCost)) {
            cout << "None\n";
            continue;
        }
        vector<Path> accepted;
        accepted.reserve(k);
        accepted.push_back(Path{firstCost, firstPath});
        vector<TrieNode> trie;
        trie.reserve(1 + k * n);
        trie.push_back(TrieNode());
        auto addTrie = [&](const string &s) {
            int cur = 0;
            for (size_t i = 0; i < s.size(); i++) {
                int v = (unsigned char)s[i];
                trie[cur].nextMask |= (1ULL << v);
                int &nx = trie[cur].child[v];
                if (nx == -1) {
                    nx = (int)trie.size();
                    trie.push_back(TrieNode());
                }
                cur = nx;
            }
        };
        addTrie(firstPath);
        priority_queue<Path, vector<Path>, CmpPath> cand;
        unordered_set<string> seen;
        seen.reserve(4096);
        seen.insert(firstPath);
        int tnode[55];
        while ((int)accepted.size() < k) {
            const string &prev = accepted.back().nodes;
            int len = (int)prev.size();
            // locate trie nodes for each prefix of prev
            {
                int cur = 0;
                for (int i = 0; i < len; i++) {
                    cur = trie[cur].child[(unsigned char)prev[i]];
                    tnode[i] = cur;
                }
            }
            memset(bannedNode, 0, sizeof(bannedNode));
            ll rootCost = 0;
            for (int i = 0; i + 1 < len; i++) {
                if (i > 0) {
                    bannedNode[(unsigned char)prev[i - 1]] = true;
                    rootCost += W[(unsigned char)prev[i - 1]][(unsigned char)prev[i]];
                }
                int spur = (unsigned char)prev[i];
                unsigned long long fm = trie[tnode[i]].nextMask;
                string spurPath;
                ll spurCost;
                if (shortestLex(spur, b, fm, spurPath, spurCost)) {
                    string total;
                    total.reserve(i + spurPath.size());
                    total.append(prev, 0, i);
                    total.append(spurPath);
                    if (seen.insert(total).second) {
                        cand.push(Path{rootCost + spurCost, total});
                    }
                }
            }
            if (cand.empty()) break;
            Path nxt = cand.top();
            cand.pop();
            accepted.push_back(nxt);
            addTrie(nxt.nodes);
        }
        if ((int)accepted.size() < k) {
            cout << "None\n";
        } else {
            const string &ans = accepted[k - 1].nodes;
            for (size_t i = 0; i < ans.size(); i++) {
                if (i) cout << '-';
                cout << (int)(unsigned char)ans[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
