#include <bits/stdc++.h>
using namespace std;

struct Node {
    int state; // 0 = {0}, 1 = {1}, 2 = {0,1}
    int u;     // number of unassigned leaves in subtree
    bool good; // can keep state 2 until all leaves in subtree queried
};

int h, N;
vector<Node> tree;
vector<int> order;

void recompute(int idx) {
    if (idx >= N) {
        // leaf
        return;
    }
    int l = 2 * idx, r = 2 * idx + 1;
    int a = tree[l].state, b = tree[r].state;
    int u = tree[l].u + tree[r].u;
    int st;
    if (a == 0 || b == 0) st = 1;
    else if (a == 1 && b == 1) st = 0;
    else st = 2;
    bool gd = false;
    if (st == 2) {
        if (a == 2 && b == 2) {
            gd = tree[l].good && tree[r].good;
        } else if (a == 1 && b == 2) {
            gd = (tree[l].u == 0) && tree[r].good;
        } else if (a == 2 && b == 1) {
            gd = (tree[r].u == 0) && tree[l].good;
        } else {
            gd = false;
        }
    }
    tree[idx].state = st;
    tree[idx].u = u;
    tree[idx].good = gd;
}

void set_leaf(int leaf_idx, int val) {
    int idx = N + leaf_idx - 1;
    tree[idx].state = val;
    tree[idx].u = 0;
    tree[idx].good = false;
    idx /= 2;
    while (idx >= 1) {
        recompute(idx);
        idx /= 2;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> h;
    N = 1 << h;
    order.resize(N);
    for (int i = 0; i < N; ++i) cin >> order[i];
    tree.resize(2 * N);
    // init leaves
    for (int i = 0; i < N; ++i) {
        int idx = N + i;
        tree[idx].state = 2;
        tree[idx].u = 1;
        tree[idx].good = true;
    }
    // init internal nodes
    for (int i = N - 1; i >= 1; --i) {
        recompute(i);
    }
    vector<int> ans;
    for (int q = 0; q < N - 1; ++q) {
        int leaf = order[q];
        // try 0
        set_leaf(leaf, 0);
        if (tree[1].state == 2 && tree[1].good) {
            ans.push_back(0);
            continue;
        }
        // try 1
        set_leaf(leaf, 1);
        // must be valid
        ans.push_back(1);
    }
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
