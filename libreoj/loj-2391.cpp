#include <bits/stdc++.h>
// 2391: Port Facility (JOISC 2017) - count two-stack assignments mod 1e9+7
using namespace std;

static const int MOD = 1000000007;
static const int INF = 1e9;

int N;
vector<int> posA, posB;
vector<int> color;
vector<int> tree1, tree2; // tree1: key=A, val=B, max; tree2: key=B, val=A, min
vector<int> idByA, idByB;

void upd1(int node, int l, int r, int idx, int val) {
    if (l == r) { tree1[node] = val; return; }
    int mid = (l + r) >> 1;
    if (idx <= mid) upd1(node << 1, l, mid, idx, val);
    else upd1(node << 1 | 1, mid + 1, r, idx, val);
    tree1[node] = max(tree1[node << 1], tree1[node << 1 | 1]);
}

void upd2(int node, int l, int r, int idx, int val) {
    if (l == r) { tree2[node] = val; return; }
    int mid = (l + r) >> 1;
    if (idx <= mid) upd2(node << 1, l, mid, idx, val);
    else upd2(node << 1 | 1, mid + 1, r, idx, val);
    tree2[node] = min(tree2[node << 1], tree2[node << 1 | 1]);
}

// find one leaf with A in [ql,qr] and B > limitB, remove it from tree1
int find1(int node, int l, int r, int ql, int qr, int limitB) {
    if (tree1[node] <= limitB) return -1;
    if (r < ql || l > qr) return -1;
    if (l == r) { tree1[node] = -INF; return l; }
    int mid = (l + r) >> 1;
    int res = find1(node << 1, l, mid, ql, qr, limitB);
    if (res != -1) {
        tree1[node] = max(tree1[node << 1], tree1[node << 1 | 1]);
        return res;
    }
    res = find1(node << 1 | 1, mid + 1, r, ql, qr, limitB);
    tree1[node] = max(tree1[node << 1], tree1[node << 1 | 1]);
    return res;
}

// find one leaf with B in [ql,qr] and A < limitA, remove it from tree2
int find2(int node, int l, int r, int ql, int qr, int limitA) {
    if (tree2[node] >= limitA) return -1;
    if (r < ql || l > qr) return -1;
    if (l == r) { tree2[node] = INF; return l; }
    int mid = (l + r) >> 1;
    int res = find2(node << 1, l, mid, ql, qr, limitA);
    if (res != -1) {
        tree2[node] = min(tree2[node << 1], tree2[node << 1 | 1]);
        return res;
    }
    res = find2(node << 1 | 1, mid + 1, r, ql, qr, limitA);
    tree2[node] = min(tree2[node << 1], tree2[node << 1 | 1]);
    return res;
}

int main() {
    scanf("%d", &N);
    int M = 2 * N;
    posA.resize(N + 1);
    posB.resize(N + 1);
    color.assign(N + 1, -1);
    idByA.assign(M + 2, 0);
    idByB.assign(M + 2, 0);
    tree1.assign(4 * M + 5, -INF);
    tree2.assign(4 * M + 5, INF);

    for (int i = 1; i <= N; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        posA[i] = a; posB[i] = b;
        idByA[a] = i; idByB[b] = i;
        upd1(1, 1, M, a, b);
        upd2(1, 1, M, b, a);
    }

    int components = 0;
    bool possible = true;
    vector<int> q;
    q.reserve(N);

    for (int start = 1; start <= N && possible; start++) {
        if (color[start] != -1) continue;
        components++;
        color[start] = 0;
        upd1(1, 1, M, posA[start], -INF);
        upd2(1, 1, M, posB[start], INF);
        q.clear();
        q.push_back(start);
        size_t head = 0;
        while (head < q.size() && possible) {
            int u = q[head++];
            int uA = posA[u], uB = posB[u], c = color[u];
            // type 1: A_u < A_v < B_u < B_v
            while (true) {
                int vA = find1(1, 1, M, uA + 1, uB - 1, uB);
                if (vA == -1) break;
                int v = idByA[vA];
                if (color[v] == -1) {
                    color[v] = 1 - c;
                    upd2(1, 1, M, posB[v], INF);
                    q.push_back(v);
                } else if (color[v] == c) {
                    possible = false; break;
                }
            }
            if (!possible) break;
            // type 2: A_v < A_u < B_v < B_u
            while (true) {
                int vB = find2(1, 1, M, uA + 1, uB - 1, uA);
                if (vB == -1) break;
                int v = idByB[vB];
                if (color[v] == -1) {
                    color[v] = 1 - c;
                    upd1(1, 1, M, posA[v], -INF);
                    q.push_back(v);
                } else if (color[v] == c) {
                    possible = false; break;
                }
            }
        }
    }

    // final validation: each color group must be non-crossing (stack compatible)
    if (possible) {
        for (int k = 0; k < 2; k++) {
            vector<pair<int,int>> g;
            for (int i = 1; i <= N; i++)
                if (color[i] == k) g.push_back({posA[i], posB[i]});
            sort(g.begin(), g.end());
            vector<int> st;
            for (auto &pr : g) {
                int a = pr.first, b = pr.second;
                while (!st.empty() && st.back() < a) st.pop_back();
                if (!st.empty() && st.back() < b) { possible = false; break; }
                st.push_back(b);
            }
            if (!possible) break;
        }
    }

    if (!possible) {
        printf("0\n");
        return 0;
    }
    long long ans = 1;
    for (int i = 0; i < components; i++) ans = ans * 2 % MOD;
    printf("%lld\n", ans);
    return 0;
}
