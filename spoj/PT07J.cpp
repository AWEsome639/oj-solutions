#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;
const int MAXM = 10000;

struct Node {
    int left, right, sum;
} tree[MAXN * 24];
int nodeCnt = 0;

int roots[MAXN + 5];
int nodeOfRank[MAXN + 5];
int nodeLabel[MAXN + 5];
int euler[MAXN + 5];
int tin[MAXN + 5], tout[MAXN + 5];
int eulerPos = 0;

vector<int> adj[MAXN + 5];

int build(int l, int r) {
    int idx = ++nodeCnt;
    tree[idx].sum = 0;
    if (l == r) {
        tree[idx].left = tree[idx].right = 0;
        return idx;
    }
    int mid = (l + r) >> 1;
    tree[idx].left = build(l, mid);
    tree[idx].right = build(mid + 1, r);
    return idx;
}

int update(int prev, int l, int r, int pos) {
    int idx = ++nodeCnt;
    tree[idx] = tree[prev];
    tree[idx].sum++;
    if (l == r) return idx;
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        tree[idx].left = update(tree[prev].left, l, mid, pos);
    } else {
        tree[idx].right = update(tree[prev].right, mid + 1, r, pos);
    }
    return idx;
}

int query(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int leftSum = tree[tree[v].left].sum - tree[tree[u].left].sum;
    if (k <= leftSum) {
        return query(tree[u].left, tree[v].left, l, mid, k);
    } else {
        return query(tree[u].right, tree[v].right, mid + 1, r, k - leftSum);
    }
}

vector<int> par_, order_;
vector<int> subSize;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> nodeLabel[i];
    }

    // sort labels descending, assign rank 1..n
    vector<pair<int,int>> labels;
    for (int i = 1; i <= n; i++) {
        labels.push_back({nodeLabel[i], i});
    }
    sort(labels.begin(), labels.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
        return a.first < b.first;
    });
    vector<int> rankOfNode(n + 1);
    for (int i = 0; i < n; i++) {
        rankOfNode[labels[i].second] = i + 1;
        nodeOfRank[i + 1] = labels[i].second;
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    par_.assign(n + 1, 0);
    subSize.assign(n + 1, 1);
    order_.reserve(n);
    {
        vector<int> st;
        st.push_back(1);
        par_[1] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            tin[u] = ++eulerPos;
            euler[eulerPos] = u;
            order_.push_back(u);
            for (int v : adj[u]) if (v != par_[u]) { par_[v] = u; st.push_back(v); }
        }
        for (int i = (int)order_.size() - 1; i > 0; --i) {
            int u = order_[i];
            subSize[par_[u]] += subSize[u];
        }
        for (int u = 1; u <= n; ++u) tout[u] = tin[u] + subSize[u] - 1;
    }

    // build persistent segment tree
    roots[0] = build(1, n);
    for (int i = 1; i <= n; i++) {
        int node = euler[i];
        int r = rankOfNode[node];
        roots[i] = update(roots[i - 1], 1, n, r);
    }

    int m;
    cin >> m;
    while (m--) {
        int x, k;
        cin >> x >> k;
        int l = tin[x], r = tout[x];
        int rank = query(roots[l - 1], roots[r], 1, n, k);
        cout << nodeOfRank[rank] << "\n";
    }

    return 0;
}
