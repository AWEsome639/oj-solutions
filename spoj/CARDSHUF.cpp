#include <cstdio>
#include <vector>
#include <cstdint>
#include <algorithm>
using namespace std;

static const int MAXN = 400005;
int lc[MAXN], rc[MAXN], sz[MAXN];
uint32_t pr[MAXN];
int nodeCnt = 0;

int newNode() {
    ++nodeCnt;
    lc[nodeCnt] = rc[nodeCnt] = 0;
    sz[nodeCnt] = 1;
    uint32_t x = (uint32_t)nodeCnt * 2654435761u + 12345u;
    x ^= x >> 13; x *= 2246822519u; x ^= x >> 15;
    pr[nodeCnt] = x;
    return nodeCnt;
}
inline void upd(int t) { if (t) sz[t] = sz[lc[t]] + sz[rc[t]] + 1; }

void split(int t, int k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (sz[lc[t]] >= k) { split(lc[t], k, a, lc[t]); b = t; upd(b); }
    else { split(rc[t], k - sz[lc[t]] - 1, rc[t], b); a = t; upd(a); }
}
int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pr[a] > pr[b]) { rc[a] = merge(rc[a], b); upd(a); return a; }
    lc[b] = merge(a, lc[b]); upd(b); return b;
}

int main() {
    int n, x;
    if (scanf("%d %d", &n, &x) != 2) return 0;
    int root = 0;
    for (int i = 1; i <= n; i++) root = merge(root, newNode());
    for (int q = 0; q < x; q++) {
        int i, j;
        if (scanf("%d %d", &i, &j) != 2) break;
        int a, rest, e, c, ls, rs;
        split(root, i - 1, a, rest);
        split(rest, 1, e, c);
        int rem2 = merge(a, c);
        split(rem2, j - 1, ls, rs);
        root = merge(merge(ls, e), rs);
    }
    // inorder traversal without recursion
    vector<int> deck;
    deck.reserve(n);
    vector<int> stack;
    int cur = root;
    while (cur || !stack.empty()) {
        while (cur) { stack.push_back(cur); cur = lc[cur]; }
        cur = stack.back(); stack.pop_back();
        deck.push_back(cur);
        cur = rc[cur];
    }
    // n - LIS(strictly increasing)
    vector<int> tails;
    tails.reserve(n);
    for (int v : deck) {
        auto it = lower_bound(tails.begin(), tails.end(), v);
        if (it == tails.end()) tails.push_back(v);
        else *it = v;
    }
    printf("%d\n", n - (int)tails.size());
    return 0;
}
