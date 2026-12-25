#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Node {
    int l, r, sz;
    unsigned prio;
    int cnt;
    ll sum;
};
static vector<Node> tr;
static unsigned rngState = 712367821u;
static unsigned rng32() {
    rngState ^= rngState << 13; rngState ^= rngState >> 17; rngState ^= rngState << 5;
    return rngState;
}
static inline int sz(int x) { return x ? tr[x].sz : 0; }
static inline ll sum(int x) { return x ? tr[x].sum : 0; }
static inline void pull(int x) {
    if (!x) return;
    tr[x].sz = 1 + sz(tr[x].l) + sz(tr[x].r);
    tr[x].sum = tr[x].cnt + sum(tr[x].l) + sum(tr[x].r);
}
static int mergeTreap(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].prio > tr[b].prio) {
        tr[a].r = mergeTreap(tr[a].r, b);
        pull(a); return a;
    } else {
        tr[b].l = mergeTreap(a, tr[b].l);
        pull(b); return b;
    }
}
// split t into a = first k nodes, b = remaining nodes
static void splitTreap(int t, int k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (sz(tr[t].l) >= k) {
        splitTreap(tr[t].l, k, a, tr[t].l);
        pull(t); b = t;
    } else {
        splitTreap(tr[t].r, k - sz(tr[t].l) - 1, tr[t].r, b);
        pull(t); a = t;
    }
}
// sum of counts of first k nodes (0-based count)
static ll prefixCount(int t, int k) {
    if (!t || k <= 0) return 0;
    if (k >= tr[t].sz) return tr[t].sum;
    int ls = sz(tr[t].l);
    if (k <= ls) return prefixCount(tr[t].l, k);
    return sum(tr[t].l) + tr[t].cnt + prefixCount(tr[t].r, k - ls - 1);
}
// return 0-based index of first node where cumulative count reaches target (1 <= target <= sum[t])
static int findByWeight(int t, ll target) {
    int off = 0;
    while (t) {
        ll lsSum = sum(tr[t].l);
        if (lsSum >= target) { t = tr[t].l; continue; }
        target -= lsSum;
        if ((ll)tr[t].cnt >= target) return off + sz(tr[t].l);
        target -= tr[t].cnt;
        off += sz(tr[t].l) + 1;
        t = tr[t].r;
    }
    return -1;
}
// Add delta to the count of the LEFTMOST node (smallest value slot) of t.
// This is NOT the treap root in general.
static int addFirst(int t, int delta) {
    if (!tr[t].l) { tr[t].cnt += delta; pull(t); return t; }
    tr[t].l = addFirst(tr[t].l, delta);
    pull(t); return t;
}
static int addAt(int t, int k, int delta) {
    int ls = sz(tr[t].l);
    if (k < ls) tr[t].l = addAt(tr[t].l, k, delta);
    else if (k == ls) tr[t].cnt += delta;
    else tr[t].r = addAt(tr[t].r, k - ls - 1, delta);
    pull(t); return t;
}
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> a(N);
    for (int i = 0; i < N; i++) scanf("%d", &a[i]);
    // Initially a[i] <= N, and every F operation increases each element by at
    // most 1; with M operations every value is always <= N + M. Thus slots
    // 1..S (S = N+M+5) cover all reachable values, and h > S means no element
    // is >= h. C-query bounds are safely clamped to [1, S].
    int S = N + M + 5; // value slots 1..S (extra zero slots at the top)
    tr.resize(S + 1);
    vector<int> freq(S + 1, 0);
    for (int x : a) if (x <= S) freq[x]++;
    int root = 0, nodes = 0;
    tr[0] = {0,0,0,0,0,0};
    for (int v = 1; v <= S; v++) {
        ++nodes;
        tr[nodes].l = tr[nodes].r = 0;
        tr[nodes].sz = 1;
        tr[nodes].prio = rng32();
        tr[nodes].cnt = freq[v];
        tr[nodes].sum = freq[v];
    }
    // O(S) Cartesian-tree construction (max-heap by priority, inorder 1..S)
    vector<int> stk;
    stk.reserve(S);
    for (int v = 1; v <= S; v++) {
        int last = 0;
        while (!stk.empty() && tr[stk.back()].prio < tr[v].prio) {
            last = stk.back(); stk.pop_back();
        }
        tr[v].l = last;
        if (!stk.empty()) tr[stk.back()].r = v;
        stk.push_back(v);
    }
    root = stk.front();
    {
        // pull in reverse preorder (children before parent)
        vector<int> order; order.reserve(S);
        vector<int> dfs; dfs.push_back(root);
        while (!dfs.empty()) {
            int x = dfs.back(); dfs.pop_back();
            order.push_back(x);
            if (tr[x].l) dfs.push_back(tr[x].l);
            if (tr[x].r) dfs.push_back(tr[x].r);
        }
        for (int i = (int)order.size() - 1; i >= 0; i--) pull(order[i]);
    }
    string op;
    for (int qi = 0; qi < M; qi++) {
        cin >> op;
        if (op[0] == 'F') {
            int c; long long h;
            cin >> c >> h;
            int H = (h < 1 ? 1 : (h > S ? S + 1 : (int)h));
            if (H > S) continue;
            ll before = prefixCount(root, H - 1);
            ll totalFromH = prefixCount(root, S) - before;
            if (totalFromH <= 0) continue;
            ll need = min((ll)c, totalFromH);
            ll target = before + need;
            // Weighted order statistic: first slot t with prefix count >= target.
            // Then r = target - prefixCount(t-1) = need - count[H..t-1],
            // so 1 <= r <= cnt[t], and exactly all buckets H..t-1 plus r of
            // bucket t are the smallest 'need' elements >= H.
            int posT = findByWeight(root, target); // 0-based
            int t = posT + 1; // value slot
            ll prefBeforeT = prefixCount(root, posT);
            int r = (int)(target - prefBeforeT); // 1 <= r <= cnt[t]
            int A, B, D, tmp;
            splitTreap(root, H - 1, A, tmp);
            int bLen = t - H; // full buckets H..t-1 shifted right
            splitTreap(tmp, bLen, B, D);
            if (bLen > 0) {
                int Bpre, Blast;
                splitTreap(B, bLen - 1, Bpre, Blast);
                int vLast = tr[Blast].cnt; // c_{t-1}
                // reuse Blast as the new zero bucket at position H
                tr[Blast].l = tr[Blast].r = 0;
                tr[Blast].sz = 1; tr[Blast].cnt = 0; tr[Blast].sum = 0;
                B = mergeTreap(Blast, Bpre);
                D = addFirst(D, vLast - r); // slot t: c_t - r + c_{t-1}
            } else {
                // t == H: there are no fully selected buckets H..t-1, so no
                // c_{t-1} term exists; only r of the elements at slot t move.
                D = addFirst(D, -r); // slot t: c_t -> c_t - r
            }
            D = addAt(D, 1, r); // slot t+1 gains the r moved elements
            root = mergeTreap(A, mergeTreap(B, D));
        } else {
            long long mn, mx;
            cin >> mn >> mx;
            if (mx < 1 || mn > S) { printf("0\n"); continue; }
            int L = mn < 1 ? 1 : (int)mn;
            int R = mx > S ? S : (int)mx;
            if (L > R) { printf("0\n"); continue; }
            ll ans = prefixCount(root, R) - prefixCount(root, L - 1);
            printf("%lld\n", ans);
        }
    }
    return 0;
}
