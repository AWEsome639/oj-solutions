#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 100000 + 5;
int lc[MAXN], rc[MAXN], sz[MAXN], valArr[MAXN], prioArr[MAXN];
bool revTag[MAXN];
int nodeCnt = 0;
mt19937 rng(20261229);
int newNode(int v) {
    int u = ++nodeCnt;
    lc[u] = rc[u] = 0;
    sz[u] = 1;
    valArr[u] = v;
    prioArr[u] = (int)(rng() & 0x7fffffff);
    revTag[u] = false;
    return u;
}
void pushUp(int u) {
    sz[u] = 1 + (lc[u] ? sz[lc[u]] : 0) + (rc[u] ? sz[rc[u]] : 0);
}
void applyRev(int u) {
    if (!u) return;
    swap(lc[u], rc[u]);
    revTag[u] ^= 1;
}
void pushDown(int u) {
    if (revTag[u]) {
        applyRev(lc[u]);
        applyRev(rc[u]);
        revTag[u] = false;
    }
}
void split(int u, int k, int &a, int &b) {
    if (!u) { a = b = 0; return; }
    pushDown(u);
    int leftSize = lc[u] ? sz[lc[u]] : 0;
    if (leftSize >= k) {
        split(lc[u], k, a, lc[u]);
        b = u;
        pushUp(b);
    } else {
        split(rc[u], k - leftSize - 1, rc[u], b);
        a = u;
        pushUp(a);
    }
}
int mergeTreap(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (prioArr[a] > prioArr[b]) {
        pushDown(a);
        rc[a] = mergeTreap(rc[a], b);
        pushUp(a);
        return a;
    } else {
        pushDown(b);
        lc[b] = mergeTreap(a, lc[b]);
        pushUp(b);
        return b;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    int root = 0;
    for (int i = 1; i <= n; i++) root = mergeTreap(root, newNode(i));
    while (m--) {
        int l, r;
        cin >> l >> r;
        int a, b, c;
        split(root, l - 1, a, b);
        split(b, r - l + 1, b, c);
        applyRev(b);
        root = mergeTreap(a, mergeTreap(b, c));
    }
    vector<int> out;
    out.reserve(n);
    vector<int> st;
    int cur = root;
    while (cur || !st.empty()) {
        while (cur) { pushDown(cur); st.push_back(cur); cur = lc[cur]; }
        cur = st.back(); st.pop_back();
        out.push_back(valArr[cur]);
        cur = rc[cur];
    }
    for (int i = 0; i < n; i++) { if (i) cout << " "; cout << out[i]; }
    cout << "\n";
    return 0;
}
