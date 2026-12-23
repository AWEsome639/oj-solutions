#include <bits/stdc++.h>
using namespace std;
struct Node {
    bool empty = true;
    long long lv = 0, rv = 0;
    bool hasDiff = false;
    int firstSign = 0, lastSign = 0;
    int runs = 0;
};
static inline int sg(long long x) { return (x > 0) - (x < 0); }
Node makeLeaf(long long v) {
    Node n;
    n.empty = false; n.lv = n.rv = v;
    return n;
}
Node mergeNode(const Node &A, const Node &B) {
    if (A.empty) return B;
    if (B.empty) return A;
    Node C;
    C.empty = false;
    C.lv = A.lv;
    C.rv = B.rv;
    int bsign = sg(B.lv - A.rv);
    // concatenate sign list of A, optional bsign, sign list of B
    C.hasDiff = false; C.runs = 0;
    auto appendSign = [&](int s, int cntRuns) {
        // append a sign-sequence summary with first=last=s? No, handled separately below
    };
    // start with A
    if (A.hasDiff) {
        C.hasDiff = true; C.runs = A.runs;
        C.firstSign = A.firstSign; C.lastSign = A.lastSign;
    }
    // append boundary sign
    if (bsign != 0) {
        if (!C.hasDiff) {
            C.hasDiff = true; C.runs = 1;
            C.firstSign = C.lastSign = bsign;
        } else {
            if (C.lastSign != bsign) ++C.runs;
            C.lastSign = bsign;
        }
    }
    // append B's sign summary
    if (B.hasDiff) {
        if (!C.hasDiff) {
            C.hasDiff = true; C.runs = B.runs;
            C.firstSign = B.firstSign; C.lastSign = B.lastSign;
        } else {
            C.runs += B.runs;
            if (C.lastSign == B.firstSign) --C.runs;
            C.lastSign = B.lastSign;
        }
    }
    return C;
}
struct SegTree {
    int sz;
    vector<Node> tr;
    void init(const vector<long long> &a) {
        int n = (int)a.size();
        sz = 1; while (sz < n) sz <<= 1;
        tr.assign(2 * sz, Node());
        for (int i = 0; i < n; ++i) tr[sz + i] = makeLeaf(a[i]);
        for (int i = sz - 1; i >= 1; --i) tr[i] = mergeNode(tr[i << 1], tr[i << 1 | 1]);
    }
    void update(int pos, long long val) {
        int p = sz + pos;
        tr[p] = makeLeaf(val);
        for (p >>= 1; p >= 1; p >>= 1) tr[p] = mergeNode(tr[p << 1], tr[p << 1 | 1]);
    }
    Node query(int l, int r) { // [l,r)
        Node L, R;
        l += sz; r += sz;
        while (l < r) {
            if (l & 1) L = mergeNode(L, tr[l++]);
            if (r & 1) R = mergeNode(tr[--r], R);
            l >>= 1; r >>= 1;
        }
        return mergeNode(L, R);
    }
};
int main() {
    int N, M;
    string out;
    while (scanf("%d %d", &N, &M) == 2) {
        if (N == 0 && M == 0) break;
        vector<long long> a(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
        SegTree st;
        st.init(a);
        for (int i = 0; i < M; ++i) {
            char op;
            int A; long long B;
            scanf(" %c %d %lld", &op, &A, &B);
            if (op == 'q') {
                Node res = st.query(A - 1, (int)B);
                int ans = 1 + (res.hasDiff ? res.runs : 0);
                out += to_string(ans);
                out.push_back('\n');
            } else {
                st.update(A - 1, B);
            }
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
