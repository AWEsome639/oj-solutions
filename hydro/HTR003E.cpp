#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

vector<vector<int>> tree;
vector<int> subN, subI, parent;
string labels;
int totalN = 0, totalI = 0;

void dfs(int n) {
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    parent[1] = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : tree[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        subN[u] += (labels[u] == 'N');
        subI[u] += (labels[u] == 'I');
        if (parent[u] != 0) {
            subN[parent[u]] += subN[u];
            subI[parent[u]] += subI[u];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    labels.resize(n + 1);
    tree.resize(n + 1);
    subN.resize(n + 1);
    subI.resize(n + 1);
    parent.resize(n + 1);

    string inputLabels;
    cin >> inputLabels;
    for (int i = 1; i <= n; ++i) {
        labels[i] = inputLabels[i - 1];
        if (labels[i] == 'N') totalN++;
        if (labels[i] == 'I') totalI++;
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    dfs(n);

    long long result = 0;

    for (int u = 1; u <= n; ++u) {
        if (labels[u] != 'O') continue;

        long long sumN = 0, sumI = 0;
        for (int v : tree[u]) {
            if (v == parent[u]) {
                sumN += totalN - subN[u];
                sumI += totalI - subI[u];
            } else {
                sumN += subN[v];
                sumI += subI[v];
            }
        }

        for (int v : tree[u]) {
            long long n_c, i_c;
            if (v == parent[u]) {
                n_c = totalN - subN[u];
                i_c = totalI - subI[u];
            } else {
                n_c = subN[v];
                i_c = subI[v];
            }

            long long validTriples = n_c * (sumI - i_c) % MOD;
            result = (result + validTriples) % MOD;
        }
    }

    cout << result << '\n';
    return 0;
}
