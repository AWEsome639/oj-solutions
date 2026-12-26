#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);

struct Node {
    ll sum, pref, suff, best;
    bool valid;
    Node() : sum(0), pref(NEG), suff(NEG), best(NEG), valid(false) {}
};

static Node mergeNode(const Node& L, const Node& R) {
    if (!L.valid) return R;
    if (!R.valid) return L;
    Node res;
    res.valid = true;
    res.sum = L.sum + R.sum;
    res.pref = max(L.pref, L.sum + R.pref);
    res.suff = max(R.suff, R.sum + L.suff);
    res.best = max(max(L.best, R.best), L.suff + R.pref);
    return res;
}

static vector<ll> arr;
static vector<Node> seg;
static int segN;

static void build() {
    seg.assign(2 * segN, Node());
    for (int i = 0; i < segN; i++) {
        if (i < (int)arr.size()) {
            Node nd;
            nd.valid = true;
            nd.sum = nd.pref = nd.suff = nd.best = arr[i];
            seg[segN + i] = nd;
        }
    }
    for (int i = segN - 1; i >= 1; i--) seg[i] = mergeNode(seg[i << 1], seg[i << 1 | 1]);
}

static Node query(int l, int r) { // 0-indexed inclusive
    Node leftRes, rightRes;
    l += segN; r += segN;
    while (l <= r) {
        if (l & 1) { leftRes = mergeNode(leftRes, seg[l]); l++; }
        if (!(r & 1)) { rightRes = mergeNode(seg[r], rightRes); r--; }
        l >>= 1; r >>= 1;
    }
    return mergeNode(leftRes, rightRes);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        arr.assign(n, 0);
        for (int i = 0; i < n; i++) scanf("%lld", &arr[i]);
        segN = 1;
        while (segN < n) segN <<= 1;
        build();
        int M;
        scanf("%d", &M);
        while (M--) {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            // convert to 0-indexed
            x1--; y1--; x2--; y2--;
            ll ans = NEG;
            if (x2 > y1) {
                ll left = query(x1, y1).suff;
                ll mid = 0;
                if (y1 + 1 <= x2 - 1) mid = query(y1 + 1, x2 - 1).sum;
                ll right = query(x2, y2).pref;
                ans = left + mid + right;
            } else {
                // overlap: x2 <= y1
                ans = max(ans, query(x2, y1).best);
                if (x1 <= x2 - 1) {
                    ans = max(ans, query(x1, x2 - 1).suff + query(x2, y2).pref);
                }
                if (y1 + 1 <= y2) {
                    ans = max(ans, query(x1, y1).suff + query(y1 + 1, y2).pref);
                }
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
