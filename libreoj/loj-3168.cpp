#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int N, K;
vector<int> s, dp;
vector<int> tree;
vector<multiset<int>> ms;

void build(int p, int l, int r) {
    tree[p] = INF;
    if (l == r) return;
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
}

void refresh(int p, int pos) {
    if (ms[pos].empty()) tree[p] = INF;
    else tree[p] = *ms[pos].begin();
}

void insert(int pos, int val) {
    ms[pos].insert(val);
    // walk up
    int p = 1, l = 0, r = (int)ms.size() - 1;
    // recompute leaf then ancestors
}

void erase(int pos, int val) {
    auto it = ms[pos].find(val);
    if (it != ms[pos].end()) ms[pos].erase(it);
}

int qry(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return INF;
    if (ql <= l && r <= qr) return tree[p];
    int mid = (l + r) / 2;
    return min(qry(p * 2, l, mid, ql, qr), qry(p * 2 + 1, mid + 1, r, ql, qr));
}

int main() {
    scanf("%d%d", &N, &K);
    static char str[300005];
    scanf("%s", str);
    s.resize(N + 1);
    dp.resize(N + 1);
    s[0] = 0;
    for (int i = 1; i <= N; ++i)
        s[i] = s[i - 1] + (str[i - 1] == 'H' ? 1 : -1);
    int V = 2 * N + 1;
    ms.assign(V, multiset<int>());
    tree.assign(4 * V, INF);

    auto add = [&](int pos, int val) {
        ms[pos].insert(val);
        tree[1] = INF;
        // update leaf and ancestors
        int p = 1, l = 0, r = V - 1;
        // descend
        while (l < r) {
            int mid = (l + r) / 2;
            if (pos <= mid) { r = mid; p = p * 2; }
            else { l = mid + 1; p = p * 2 + 1; }
        }
        tree[p] = ms[pos].empty() ? INF : *ms[pos].begin();
        // ascend
        while (p > 1) {
            p /= 2;
            tree[p] = min(tree[p * 2], tree[p * 2 + 1]);
        }
    };
    auto del = [&](int pos, int val) {
        auto it = ms[pos].find(val);
        if (it != ms[pos].end()) ms[pos].erase(it);
        int p = 1, l = 0, r = V - 1;
        while (l < r) {
            int mid = (l + r) / 2;
            if (pos <= mid) { r = mid; p = p * 2; }
            else { l = mid + 1; p = p * 2 + 1; }
        }
        tree[p] = ms[pos].empty() ? INF : *ms[pos].begin();
        while (p > 1) {
            p /= 2;
            tree[p] = min(tree[p * 2], tree[p * 2 + 1]);
        }
    };

    add(s[0] + N, 0);
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        int leave = i - K - 1;
        if (leave >= 0) del(s[leave] + N, dp[leave]);
        int lo = 0, hi = s[i] - 1 + N;
        int good = (lo <= hi) ? qry(1, 0, V - 1, lo, hi) : INF;
        int bad = qry(1, 0, V - 1, s[i] + N, V - 1);
        dp[i] = min(good, bad + 1);
        add(s[i] + N, dp[i]);
    }
    printf("%d\n", dp[N]);
    return 0;
}
// Time: O(N log N), Memory: O(N)
