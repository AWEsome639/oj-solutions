#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        char sbuf[200005];
        scanf("%s", sbuf);
        int n = (int)strlen(sbuf);
        vector<int> par(n + 5, 0), bit(n + 5, 0), depth(n + 5, 0), earliest(n + 5, 0);
        int nodes = 0; // root = 0
        bit[0] = -1;
        unordered_map<long long, int> child;
        child.reserve((size_t)n * 2 + 10);
        int state = 0;
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            int c = (sbuf[i - 1] == '0') ? 0 : 1;
            if (c == 0 && depth[state] >= 2 && bit[state] == 0 && bit[par[state]] == 1) {
                int V = par[par[state]];
                state = V;
                if (i - earliest[V] > ans) ans = i - earliest[V];
            } else {
                long long key = ((long long)state << 1) | (long long)c;
                auto it = child.find(key);
                int v;
                if (it != child.end()) v = it->second;
                else {
                    v = ++nodes;
                    child[key] = v;
                    par[v] = state;
                    bit[v] = c;
                    depth[v] = depth[state] + 1;
                    earliest[v] = 0;
                }
                state = v;
                earliest[v] = i;
            }
        }
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
