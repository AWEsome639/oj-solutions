#include <bits/stdc++.h>
using namespace std;

const long long NEG = -(1LL << 60);

struct Node {
    int len;
    long long full;
    long long dp[4][4];
};

int n, q;
vector<long long> a;
vector<Node> tr;

Node makeLeaf(long long v) {
    Node x;
    x.len = 1;
    x.full = v;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) x.dp[i][j] = NEG;
    x.dp[0][0] = 0;
    if (v > 0) x.dp[1][1] = v;
    return x;
}

Node mergeNode(const Node &L, const Node &R) {
    Node X;
    X.len = L.len + R.len;
    X.full = (X.len <= 3) ? L.full + R.full : NEG;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) X.dp[i][j] = NEG;
    for (int lp = 0; lp < 4; ++lp)
        for (int ls = 0; ls < 4; ++ls) {
            if (L.dp[lp][ls] == NEG) continue;
            for (int rp = 0; rp < 4; ++rp)
                for (int rs = 0; rs < 4; ++rs) {
                    if (R.dp[rp][rs] == NEG) continue;
                    if (ls + rp >= 4) continue;
                    int pre = (lp == L.len) ? min(3, L.len + rp) : lp;
                    int suf = (rs == R.len) ? min(3, R.len + ls) : rs;
                    X.dp[pre][suf] = max(X.dp[pre][suf], L.dp[lp][ls] + R.dp[rp][rs]);
                }
        }
    return X;
}

void build(int o, int l, int r) {
    if (l == r) { tr[o] = makeLeaf(a[l]); return; }
    int mid = (l + r) / 2;
    build(o * 2, l, mid);
    build(o * 2 + 1, mid + 1, r);
    tr[o] = mergeNode(tr[o * 2], tr[o * 2 + 1]);
}

void update(int o, int l, int r, int pos, long long v) {
    if (l == r) { tr[o] = makeLeaf(v); return; }
    int mid = (l + r) / 2;
    if (pos <= mid) update(o * 2, l, mid, pos, v);
    else update(o * 2 + 1, mid + 1, r, pos, v);
    tr[o] = mergeNode(tr[o * 2], tr[o * 2 + 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    tr.resize(4 * n + 5);
    build(1, 1, n);
    auto answer = [&]() -> long long {
        long long ans = NEG;
        for (int p = 0; p < 4; ++p)
            for (int s = 0; s < 4; ++s)
                if (p + s < 4) ans = max(ans, tr[1].dp[p][s]);
        return ans;
    };
    cout << answer() << '\n';
    cin >> q;
    while (q--) {
        int p; long long v;
        cin >> p >> v;
        update(1, 1, n, p, v);
        cout << answer() << '\n';
    }
    return 0;
}
// Time: O((n+q) log n), Memory: O(n)
