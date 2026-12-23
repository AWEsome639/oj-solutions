#include <bits/stdc++.h>
using namespace std;
struct Treap {
    struct Node { int l = 0, r = 0, sz = 0, val = 0, add = 0; bool rev = false; unsigned pri = 0; };
    vector<Node> t;
    uint32_t seed = 713267821u;
    Treap(int n) { t.resize(n + 1); t[0].sz = 0; }
    uint32_t rng() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
    int sz(int x) const { return x ? t[x].sz : 0; }
    void pull(int x) { t[x].sz = 1 + sz(t[x].l) + sz(t[x].r); }
    void applyRev(int x) {
        if (!x) return;
        swap(t[x].l, t[x].r);
        t[x].rev ^= 1;
    }
    void applyAdd(int x, int d) {
        if (!x) return;
        t[x].val = (t[x].val + d) % 26;
        t[x].add = (t[x].add + d) % 26;
    }
    void push(int x) {
        if (!x) return;
        if (t[x].rev) { applyRev(t[x].l); applyRev(t[x].r); t[x].rev = false; }
        if (t[x].add) { applyAdd(t[x].l, t[x].add); applyAdd(t[x].r, t[x].add); t[x].add = 0; }
    }
    int newNode(int val) {
        ++cnt; t[cnt].l = t[cnt].r = 0; t[cnt].sz = 1; t[cnt].val = val; t[cnt].add = 0; t[cnt].rev = false; t[cnt].pri = rng(); return cnt;
    }
    int cnt = 0;
    void split(int root, int k, int &a, int &b) { // first k nodes -> a
        if (!root) { a = b = 0; return; }
        push(root);
        if (sz(t[root].l) >= k) {
            split(t[root].l, k, a, t[root].l);
            b = root; pull(b);
        } else {
            split(t[root].r, k - sz(t[root].l) - 1, t[root].r, b);
            a = root; pull(a);
        }
    }
    int merge(int a, int b) {
        if (!a || !b) return a | b;
        if (t[a].pri > t[b].pri) {
            push(a); t[a].r = merge(t[a].r, b); pull(a); return a;
        } else {
            push(b); t[b].l = merge(a, t[b].l); pull(b); return b;
        }
    }
    void inorder(int x, string &out) {
        if (!x) return;
        push(x);
        inorder(t[x].l, out);
        out.push_back(char('a' + t[x].val));
        inorder(t[x].r, out);
    }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string outAll;
    while (T--) {
        char sbuf[100005];
        int N;
        scanf("%s %d", sbuf, &N);
        string s = sbuf;
        int n = (int)s.size();
        Treap tr(n);
        int root = 0;
        for (int i = 0; i < n; ++i) root = tr.merge(root, tr.newNode(s[i] - 'a'));
        for (int qi = 0; qi < N; ++qi) {
            int I, J, K, L;
            scanf("%d %d %d %d", &I, &J, &K, &L);
            int lenA = J - I + 1;
            int lenM = K - J - 1;
            int lenB = L - K + 1;
            int P, A, M, B, Q, tmp;
            tr.split(root, I - 1, P, tmp);
            tr.split(tmp, lenA, A, tmp);
            tr.split(tmp, lenM, M, tmp);
            tr.split(tmp, lenB, B, Q);
            tr.applyRev(B); tr.applyAdd(B, 1);
            tr.applyRev(A); tr.applyAdd(A, 1);
            root = tr.merge(P, tr.merge(B, tr.merge(M, tr.merge(A, Q))));
        }
        string res; res.reserve(n);
        tr.inorder(root, res);
        outAll += res;
        outAll.push_back('\n');
    }
    fwrite(outAll.data(), 1, outAll.size(), stdout);
    return 0;
}
