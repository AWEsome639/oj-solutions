#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m, idx;
        cin >> n >> m >> idx;
        vector<int> head(n + 1, -1), rhead(n + 1, -1), indeg(n + 1, 0);
        vector<int> to(m), nxt(m), rto(m), rnxt(m);
        int ec = 0, rec = 0;
        for (int i = 0; i < m; ++i) {
            int a, b;
            cin >> a >> b;
            to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
            rto[rec] = a; rnxt[rec] = rhead[b]; rhead[b] = rec++;
            indeg[b]++;
        }
        queue<int> q;
        for (int i = 1; i <= n; ++i) if (indeg[i] == 0) q.push(i);
        int seen = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ++seen;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (--indeg[v] == 0) q.push(v);
            }
        }
        if (seen != n) { cout << -1 << '\n'; continue; }
        vector<char> vis(n + 1, 0);
        int lower = 0;
        queue<int> q1;
        q1.push(idx); vis[idx] = 1;
        while (!q1.empty()) {
            int u = q1.front(); q1.pop();
            for (int e = rhead[u]; e != -1; e = rnxt[e]) {
                int v = rto[e];
                if (!vis[v]) { vis[v] = 1; ++lower; q1.push(v); }
            }
        }
        fill(vis.begin(), vis.end(), 0);
        int upper = 0;
        queue<int> q2;
        q2.push(idx); vis[idx] = 1;
        while (!q2.empty()) {
            int u = q2.front(); q2.pop();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (!vis[v]) { vis[v] = 1; ++upper; q2.push(v); }
            }
        }
        int l = lower + 1, r = n - upper;
        if (l > r) { cout << -1 << '\n'; continue; }
        string out;
        out += to_string(r - l + 1);
        out.push_back('\n');
        for (int x = l; x <= r; ++x) {
            if (x > l) out.push_back(' ');
            out += to_string(x);
        }
        out.push_back('\n');
        cout << out;
    }
    return 0;
}
