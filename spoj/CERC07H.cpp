#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string line;
    bool firstCase = true;
    while (getline(cin, line)) {
        string s;
        for (size_t i = 0; i < line.size(); i++) if (!isspace((unsigned char)line[i])) s.push_back(line[i]);
        if (s.empty()) continue;
        int H = atoi(s.c_str());
        if (H == 0) break;
        int R = 2 * H - 1;
        vector<string> rows(R);
        for (int r = 0; r < R; r++) {
            string cur;
            while (true) {
                if (!getline(cin, line)) break;
                cur.clear();
                for (size_t i = 0; i < line.size(); i++) if (!isspace((unsigned char)line[i])) cur.push_back(line[i]);
                if (!cur.empty()) break;
            }
            rows[r] = cur;
        }
        vector<vector<int> > id(R);
        vector<char> ch;
        int N = 0;
        for (int r = 0; r < R; r++) {
            int len = (int)rows[r].size();
            id[r].resize(len);
            for (int c = 0; c < len; c++) {
                id[r][c] = N++;
                ch.push_back(rows[r][c]);
            }
        }
        vector<vector<int> > adj(N);
        auto addEdge = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
        for (int r = 0; r < R; r++) {
            int len = (int)rows[r].size();
            for (int c = 0; c < len; c++) {
                if (c + 1 < len) addEdge(id[r][c], id[r][c + 1]);
            }
        }
        for (int r = 0; r + 1 < R; r++) {
            int len = (int)rows[r].size();
            int nlen = (int)rows[r + 1].size();
            if (nlen == len + 1) {
                for (int c = 0; c < len; c++) {
                    addEdge(id[r][c], id[r + 1][c]);
                    addEdge(id[r][c], id[r + 1][c + 1]);
                }
            } else {
                for (int c = 0; c < len; c++) {
                    if (c - 1 >= 0 && c - 1 < nlen) addEdge(id[r][c], id[r + 1][c - 1]);
                    if (c < nlen) addEdge(id[r][c], id[r + 1][c]);
                }
            }
        }
        const long long INF = (long long)1e15;
        vector<array<long long, 16> > dp(N);
        for (int i = 0; i < N; i++) for (int m = 0; m < 16; m++) dp[i][m] = INF;
        auto weight = [&](int v) -> long long { return ch[v] == '.' ? 1 : 0; };
        // base for single terminals
        for (int v = 0; v < N; v++) {
            char c = ch[v];
            if (c >= 'A' && c <= 'D') dp[v][1 << (c - 'A')] = 0;
        }
        for (int mask = 1; mask < 16; mask++) {
            // combine submasks
            for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
                int other = mask ^ sub;
                if (other == 0) continue;
                if (sub > other) continue;
                for (int v = 0; v < N; v++) {
                    if (dp[v][sub] < INF && dp[v][other] < INF) {
                        long long val = dp[v][sub] + dp[v][other] - weight(v);
                        if (val < dp[v][mask]) dp[v][mask] = val;
                    }
                }
            }
            // Dijkstra relax
            priority_queue<pair<long long,int>, vector<pair<long long,int> >, greater<pair<long long,int> > > pq;
            for (int v = 0; v < N; v++) if (dp[v][mask] < INF) pq.push(make_pair(dp[v][mask], v));
            while (!pq.empty()) {
                pair<long long,int> top = pq.top(); pq.pop();
                long long d = top.first; int u = top.second;
                if (d != dp[u][mask]) continue;
                for (size_t e = 0; e < adj[u].size(); e++) {
                    int to = adj[u][e];
                    long long nd = d + weight(to);
                    if (nd < dp[to][mask]) {
                        dp[to][mask] = nd;
                        pq.push(make_pair(nd, to));
                    }
                }
            }
        }
        long long ans = INF;
        for (int v = 0; v < N; v++) if (dp[v][15] < ans) ans = dp[v][15];
        cout << "You have to buy " << ans << " parcels.\n";
    }
    return 0;
}
