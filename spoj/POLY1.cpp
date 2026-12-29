#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        int T = n - 2;
        vector<array<int,3> > tri(T);
        map<pair<int,int>, int> owner;
        vector<vector<int> > adj(T);
        for (int i = 0; i < T; i++) {
            int a, b, c;
            cin >> a >> b >> c;
            tri[i] = {a, b, c};
            int v[3] = {a, b, c};
            for (int e = 0; e < 3; e++) {
                int x = v[e], y = v[(e + 1) % 3];
                if (x > y) swap(x, y);
                pair<int,int> key = make_pair(x, y);
                map<pair<int,int>, int>::iterator it = owner.find(key);
                if (it == owner.end()) owner[key] = i;
                else {
                    int j = it->second;
                    adj[i].push_back(j);
                    adj[j].push_back(i);
                }
            }
        }
        if (T == 1) { cout << 1 << "\n"; continue; }
        int best = 1;
        vector<int> dist(T, -1);
        vector<int> branch(T, -1);
        vector<int> q(T);
        for (int s = 0; s < T; s++) {
            fill(dist.begin(), dist.end(), -1);
            fill(branch.begin(), branch.end(), -1);
            int head = 0, tail = 0;
            q[tail++] = s;
            dist[s] = 0;
            while (head < tail) {
                int u = q[head++];
                for (size_t e = 0; e < adj[u].size(); e++) {
                    int v = adj[u][e];
                    if (dist[v] != -1) continue;
                    dist[v] = dist[u] + 1;
                    branch[v] = (u == s) ? v : branch[u];
                    q[tail++] = v;
                }
            }
            map<int,int> h;
            for (int i = 0; i < T; i++) {
                if (i == s) continue;
                int b = branch[i];
                map<int,int>::iterator it = h.find(b);
                if (it == h.end() || it->second < dist[i]) h[b] = dist[i];
            }
            vector<int> vals;
            for (map<int,int>::iterator it = h.begin(); it != h.end(); it++) vals.push_back(it->second);
            sort(vals.rbegin(), vals.rend());
            int sum = 1;
            for (size_t k = 0; k < vals.size() && k < 3; k++) sum += vals[k];
            if (sum > best) best = sum;
        }
        cout << best << "\n";
    }
    return 0;
}
