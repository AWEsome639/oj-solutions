#include <bits/stdc++.h>
using namespace std;

// Segment tree: range add, global maximum. Domain j = 0..m (m = |b|).
struct SegTree {
    int n;
    vector<int> mx, tag;
    void init(const vector<int>& a) {
        n = (int)a.size();
        mx.assign(4 * n + 4, 0);
        tag.assign(4 * n + 4, 0);
        build(1, 0, n - 1, a);
    }
    void build(int p, int l, int r, const vector<int>& a) {
        tag[p] = 0;
        if (l == r) { mx[p] = a[l]; return; }
        int mid = (l + r) >> 1;
        build(p << 1, l, mid, a);
        build(p << 1 | 1, mid + 1, r, a);
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    void apply(int p, int v) { mx[p] += v; tag[p] += v; }
    void push(int p) {
        if (tag[p]) {
            apply(p << 1, tag[p]);
            apply(p << 1 | 1, tag[p]);
            tag[p] = 0;
        }
    }
    void add(int p, int l, int r, int ql, int qr, int v) {
        if (ql > r || qr < l || ql > qr) return;
        if (ql <= l && r <= qr) { apply(p, v); return; }
        push(p);
        int mid = (l + r) >> 1;
        add(p << 1, l, mid, ql, qr, v);
        add(p << 1 | 1, mid + 1, r, ql, qr, v);
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    void add(int l, int r, int v) {
        if (l < 0) l = 0;
        if (r >= n) r = n - 1;
        if (l <= r) add(1, 0, n - 1, l, r, v);
    }
    int getMax() const { return mx[1]; }
};

static int id(char ch) {
    if (ch == 'A') return 0;
    if (ch == 'C') return 1;
    if (ch == 'G') return 2;
    return 3; // T
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        static char sa[100005], sb[100005];
        scanf("%s %s", sa, sb);
        int na = (int)strlen(sa), nb = (int)strlen(sb);
        int total[4] = {0, 0, 0, 0};
        for (int i = 0; i < na; i++) total[id(sa[i])]++;
        for (int i = 0; i < nb; i++) total[id(sb[i])]++;
        vector<int> occ[4];
        for (int j = 1; j <= nb; j++) occ[id(sb[j - 1])].push_back(j);
        // first j (0..nb) with Q_j[c] >= k ; k>=1
        // returns nb+1 if k > occurrences in b
        struct Helper {
            int nb;
            vector<int>* occ;
            int firstj(int c, int k) {
                if (k <= 0) return 0;
                if (k > (int)occ[c].size()) return nb + 1;
                return occ[c][k - 1];
            }
        } H;
        H.nb = nb; H.occ = occ;

        // initial f(0, j) for j = 0..nb
        vector<int> init(nb + 1);
        int q[4] = {0, 0, 0, 0};
        for (int j = 0; j <= nb; j++) {
            if (j > 0) q[id(sb[j - 1])]++;
            int val = 0;
            for (int c = 0; c < 4; c++) val += min(q[c], total[c] - q[c]);
            init[j] = val;
        }
        SegTree st;
        st.init(init);
        int ans = st.getMax();
        int acnt[4] = {0, 0, 0, 0};
        for (int i = 1; i <= na; i++) {
            int c = id(sa[i - 1]);
            int Aprev = acnt[c];
            acnt[c]++;
            int Tc = total[c];
            int half = (Tc >= 2) ? (Tc - 2) / 2 : -1;
            int kplus = half - Aprev;
            // delta = +1 where Q_j[c] <= kplus
            if (kplus >= 0) {
                int e = H.firstj(c, kplus + 1) - 1;
                st.add(0, e, +1);
            }
            // delta = -1 where Q_j[c] >= kplus + 1
            if (kplus + 1 <= 0) {
                st.add(0, nb, -1);
            } else {
                int s = H.firstj(c, kplus + 1);
                if (s <= nb) st.add(s, nb, -1);
            }
            // odd T: delta = 0 at Q_j[c] == kplus + 1 -> add back +1 there
            if (Tc & 1) {
                int km = kplus + 1;
                if (km >= 0) {
                    int l = (km == 0) ? 0 : H.firstj(c, km);
                    int r = H.firstj(c, km + 1) - 1;
                    if (l <= nb && l <= r) st.add(l, r, +1);
                }
            }
            ans = max(ans, st.getMax());
        }
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O((|a|+|b|) log |b|), Memory: O(|b|)
