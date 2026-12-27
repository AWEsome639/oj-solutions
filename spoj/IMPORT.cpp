#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string line;
    while (cin >> N) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        vector<string> adj(26, ""), raw(26, "");
        vector<long double> val(26, 0.0L);
        vector<bool> has(26, false);
        vector<int> dist(26, -1);
        queue<int> q;
        for (int i = 0; i < N; ++i) {
            getline(cin, line);
            stringstream ss(line);
            char p;
            long double v;
            string s;
            ss >> p >> v >> s;
            int idx = p - 'A';
            has[idx] = true;
            val[idx] = v;
            raw[idx] = s;
            for (char c : s) {
                if (c == '*') {
                    dist[idx] = 0;
                    q.push(idx);
                }
            }
        }
        for (int i = 0; i < 26; ++i) {
            if (!has[i]) continue;
            for (char c : raw[i]) {
                if (c == '*') continue;
                int j = c - 'A';
                if (j >= 0 && j < 26 && has[j]) {
                    adj[i].push_back(c);
                    adj[j].push_back((char)('A' + i));
                }
            }
        }
        // BFS
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (char c : adj[u]) {
                if (c == '*') continue;
                int v = c - 'A';
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        long double best = -1.0L;
        char bestc = 'Z';
        for (int i = 0; i < 26; ++i) {
            if (!has[i]) continue;
            int d = dist[i];
            if (d == -1) continue; // unreachable? but problem says at least one '*'
            long double score = val[i] * pow(0.95L, d);
            if (score > best + 1e-12L) {
                best = score;
                bestc = 'A' + i;
            } else if (fabsl(score - best) <= 1e-12L) {
                if (i < bestc - 'A') {
                    bestc = 'A' + i;
                }
            }
        }
        cout << "Import from " << bestc << "\n";
    }
    return 0;
}
