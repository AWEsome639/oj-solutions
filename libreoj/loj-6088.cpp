#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> par, val, ans;
vector<vector<int>> ch;
vector<int> addNode;
vector<pair<int,int>> op; // 0 add x, 1 back x

vector<int> tails;
int lisLen = 0;
vector<pair<int,int>> history;

void dfs(int u) {
    if (u != 0) {
        int x = val[u];
        int pos = upper_bound(tails.begin(), tails.end(), x) - tails.begin();
        if (pos == (int)tails.size()) {
            tails.push_back(x);
            history.push_back({pos, -1});
        } else {
            history.push_back({pos, tails[pos]});
            tails[pos] = x;
        }
        lisLen = (int)tails.size();
        ans[u] = lisLen;
    }
    for (int v : ch[u]) dfs(v);
    if (u != 0) {
        auto h = history.back(); history.pop_back();
        if (h.second == -1) tails.pop_back();
        else tails[h.first] = h.second;
        lisLen = (int)tails.size();
    }
}

int main() {
    scanf("%d", &n);
    par.resize(n + 1); val.resize(n + 1); ans.resize(n + 1);
    ch.resize(n + 1);
    addNode.resize(n + 1);
    op.resize(n);
    int nodes = 0;
    int cur = 0;
    int adds = 0;
    for (int i = 0; i < n; i++) {
        int o, x;
        scanf("%d %d", &o, &x);
        op[i] = {o, x};
        if (o == 0) {
            ++nodes;
            par[nodes] = cur;
            val[nodes] = x;
            ch[cur].push_back(nodes);
            addNode[++adds] = nodes;
            cur = nodes;
        } else {
            cur = addNode[x];
        }
    }
    dfs(0);
    adds = 0; cur = 0;
    for (int i = 0; i < n; i++) {
        if (op[i].first == 0) {
            adds++;
            cur = addNode[adds];
            printf("%d\n", ans[cur]);
        } else {
            cur = addNode[op[i].second];
            printf("%d\n", ans[cur]);
        }
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
