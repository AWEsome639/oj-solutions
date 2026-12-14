#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000000;
int spf[MAXV + 1];

void sieve() {
    for (int i = 2; i <= MAXV; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            for (long long j = 1LL * i * i; j <= MAXV; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
}

int main() {
    sieve();
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    unordered_map<int, int> pos;
    pos.reserve(n * 2);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        pos[a[i]] = i;
    }
    vector<vector<int>> g(n);
    for (int i = 0; i < n; ++i) {
        int v = a[i];
        while (v > 1) {
            int p = spf[v];
            int u = a[i] / p;
            auto it = pos.find(u);
            if (it != pos.end()) {
                g[i].push_back(it->second);
                g[it->second].push_back(i);
            }
            while (v % p == 0) v /= p;
        }
    }
    vector<int> color(n, -1);
    for (int s = 0; s < n; ++s) {
        if (color[s] != -1) continue;
        queue<int> q;
        q.push(s);
        color[s] = 2;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (color[v] == -1) {
                    color[v] = 3 - color[u];
                    q.push(v);
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        printf("%d%c", color[i], i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log MAXV), Memory: O(n + MAXV)
