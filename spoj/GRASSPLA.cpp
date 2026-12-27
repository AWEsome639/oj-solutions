#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXN = 100005;

int N, M;
vector<int> tree[MAXN];

// HLD arrays
int parent[MAXN], depth[MAXN], heavy[MAXN], sz[MAXN];
int head[MAXN], pos[MAXN], cur_pos;

// Segment Tree
struct SegmentTree {
    struct Node {
        long long sum, lazy;
    } t[MAXN * 4];

    void apply(int v, int l, int r, long long val) {
        t[v].sum += (long long)(r - l + 1) * val;
        t[v].lazy += val;
    }

    void push(int v, int l, int r) {
        if (t[v].lazy) {
            if (l != r) {
                int m = (l + r) / 2;
                apply(v * 2, l, m, t[v].lazy);
                apply(v * 2 + 1, m + 1, r, t[v].lazy);
            }
            t[v].lazy = 0;
        }
    }

    void update(int v, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(v, l, r, val); return; }
        push(v, l, r);
        int m = (l + r) / 2;
        update(v*2, l, m, ql, qr, val);
        update(v*2+1, m+1, r, ql, qr, val);
        t[v].sum = t[v*2].sum + t[v*2+1].sum;
    }

    long long query(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return t[v].sum;
        push(v, l, r);
        int m = (l + r) / 2;
        return query(v*2, l, m, ql, qr) + query(v*2+1, m+1, r, ql, qr);
    }

    void range_add(int l, int r, long long val) {
        if (l <= r) update(1, 1, N, l, r, val);
    }

    long long range_sum(int l, int r) {
        if (l > r) return 0;
        return query(1, 1, N, l, r);
    }
} seg;

// 迭代DFS1: 计算parent, depth, sz, heavy
void dfs1(int root) {
    for (int i = 1; i <= N; ++i) {
        parent[i] = 0;
        depth[i] = 0;
        sz[i] = 0;
        heavy[i] = 0;
    }
    vector<int> stk, post;
    stk.push_back(root);
    parent[root] = 0;
    depth[root] = 0;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        post.push_back(u);
        for (int v : tree[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                stk.push_back(v);
            }
        }
    }
    // 反向处理size和heavy
    for (int i = post.size() - 1; i >= 0; --i) {
        int u = post[i];
        sz[u] = 1;
        int max_sz = 0;
        for (int v : tree[u]) {
            if (v != parent[u]) {
                sz[u] += sz[v];
                if (sz[v] > max_sz) {
                    max_sz = sz[v];
                    heavy[u] = v;
                }
            }
        }
    }
}

// 迭代DFS2: 分配head, pos
void dfs2(int root) {
    cur_pos = 1;
    vector<pair<int, int>> stk; // {u, state}, state=0: pre, 1: post
    stk.push_back({root, 0});
    head[root] = root;
    while (!stk.empty()) {
        int u = stk.back().first;
        int state = stk.back().second;
        stk.pop_back();
        if (state == 0) {
            pos[u] = cur_pos++;
            // 先处理重儿子
            if (heavy[u]) {
                head[heavy[u]] = head[u];
                stk.push_back({u, 1}); // post
                stk.push_back({heavy[u], 0});
            } else {
                // 叶子节点
            }
        } else {
            // 处理轻儿子
            for (int v : tree[u]) {
                if (v != parent[u] && v != heavy[u]) {
                    head[v] = v;
                    stk.push_back({v, 0});
                }
            }
        }
    }
}

// HLD路径操作（不包含LCA节点本身）
void path_update(int u, int v) {
    while (head[u] != head[v]) {
        if (depth[head[u]] < depth[head[v]]) swap(u, v);
        seg.range_add(pos[head[u]], pos[u], 1);
        u = parent[head[u]];
    }
    if (u == v) return;
    if (depth[u] > depth[v]) swap(u, v);
    // u为LCA，排除u本身
    seg.range_add(pos[u]+1, pos[v], 1);
}

long long path_query(int u, int v) {
    long long res = 0;
    while (head[u] != head[v]) {
        if (depth[head[u]] < depth[head[v]]) swap(u, v);
        res += seg.range_sum(pos[head[u]], pos[u]);
        u = parent[head[u]];
    }
    if (u == v) return res;
    if (depth[u] > depth[v]) swap(u, v);
    // u为LCA，排除u本身
    res += seg.range_sum(pos[u]+1, pos[v]);
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i < N; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    dfs1(1);
    dfs2(1);

    char op[2];
    int a, b;
    for (int i = 0; i < M; ++i) {
        scanf("%s%d%d", op, &a, &b);
        if (op[0] == 'P') {
            path_update(a, b);
        } else {
            printf("%lld\n", path_query(a, b));
        }
    }
    return 0;
}
