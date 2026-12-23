#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 100000 + 5;
long long keyv[MAXN], lazyv[MAXN];
int lc[MAXN], rc[MAXN], idxv[MAXN];
unsigned int prio[MAXN];
int nodes = 0;
static unsigned int rngState = 712367821u;
static inline unsigned int rng() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}
static inline void addTag(int t, long long d) {
    if (!t) return;
    keyv[t] += d;
    lazyv[t] += d;
}
static inline void push(int t) {
    if (t && lazyv[t]) {
        addTag(lc[t], lazyv[t]);
        addTag(rc[t], lazyv[t]);
        lazyv[t] = 0;
    }
}
// split root into a (keys < key) and b (keys >= key)
void split(int t, long long key, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    push(t);
    if (keyv[t] < key) {
        a = t;
        split(rc[t], key, rc[t], b);
    } else {
        b = t;
        split(lc[t], key, a, lc[t]);
    }
}
int mergeTreap(int a, int b) {
    if (!a || !b) return a | b;
    if (prio[a] > prio[b]) {
        push(a);
        rc[a] = mergeTreap(rc[a], b);
        return a;
    } else {
        push(b);
        lc[b] = mergeTreap(a, lc[b]);
        return b;
    }
}
int newnode(long long key, int idx) {
    int t = ++nodes;
    keyv[t] = key; lazyv[t] = 0; lc[t] = rc[t] = 0; idxv[t] = idx; prio[t] = rng();
    return t;
}
vector<long long> ans;
void inorder(int t) {
    if (!t) return;
    push(t);
    inorder(lc[t]);
    ans[idxv[t]] = keyv[t];
    inorder(rc[t]);
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ans.assign(n, 0);
    int root = 0;
    for (int i = 0; i < n; ++i) {
        long long h;
        scanf("%lld", &h);
        int L, R;
        split(root, h, L, R);
        addTag(R, 1);
        int node = newnode(h, i);
        root = mergeTreap(mergeTreap(L, node), R);
    }
    inorder(root);
    string out;
    out.reserve((size_t)n * 12);
    for (int i = 0; i < n; ++i) {
        out += to_string(ans[i]);
        out.push_back(i + 1 == n ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
