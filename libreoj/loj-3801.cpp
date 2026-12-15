#include <bits/stdc++.h>
using namespace std;

struct Trie {
    vector<array<int, 2> > son;
    vector<int> cnt;
    Trie(size_t reserveNodes) {
        son.reserve(reserveNodes);
        cnt.reserve(reserveNodes);
        son.push_back(array<int, 2>{{0, 0}});
        cnt.push_back(0);
    }
    int newNode() {
        son.push_back(array<int, 2>{{0, 0}});
        cnt.push_back(0);
        return (int)son.size() - 1;
    }
    int insert(int prev, int x) {
        int ret = newNode();
        int cur = ret;
        for (int bit = 29; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            son[cur][b ^ 1] = son[prev][b ^ 1];
            int nxt = newNode();
            son[cur][b] = nxt;
            cnt[cur] = cnt[prev] + 1;
            prev = son[prev][b];
            cur = nxt;
        }
        cnt[cur] = cnt[prev] + 1; // count leaves too
        return ret;
    }
    int query(int l, int r, int x) const {
        int ans = 0;
        for (int bit = 29; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            int rr = son[r][b ^ 1];
            int ll = son[l][b ^ 1];
            if (cnt[rr] - cnt[ll] > 0) {
                ans |= (1 << bit);
                r = rr;
                l = ll;
            } else {
                r = son[r][b];
                l = son[l][b];
            }
        }
        return ans;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    Trie trie((size_t)n * 31 + 5);
    vector<int> root(n + 1, 0);
    root[0] = 0; // empty node 0
    for (int i = 1; i <= n; i++) root[i] = trie.insert(root[i - 1], a[i]);

    vector<int> idx(n);
    for (int i = 0; i < n; i++) idx[i] = i + 1;
    sort(idx.begin(), idx.end(), [&](int x, int y) {
        if (a[x] != a[y]) return a[x] > a[y];
        return x < y;
    });

    vector<int> L1(n + 1, 0), L2(n + 1, 0);
    vector<int> R1(n + 1, n + 1), R2(n + 1, n + 1);
    set<int> pos;
    for (int t = 0; t < n; t++) {
        int i = idx[t];
        set<int>::iterator it = pos.lower_bound(i);
        if (it != pos.end()) {
            R1[i] = *it;
            set<int>::iterator it2 = it;
            ++it2;
            if (it2 != pos.end()) R2[i] = *it2;
        }
        if (it != pos.begin()) {
            set<int>::iterator itl = it;
            --itl;
            L1[i] = *itl;
            if (itl != pos.begin()) {
                --itl;
                L2[i] = *itl;
            }
        }
        pos.insert(i);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        // the global maximum can never be the second maximum of any interval
        if (L1[i] == 0 && R1[i] == n + 1) continue;
        int l = L2[i] + 1;
        int r = R2[i] - 1; // R2 sentinel is n+1
        if (l <= r) {
            int cand = trie.query(root[l - 1], root[r], a[i]);
            if (cand > ans) ans = cand;
        }
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log V), Memory: O(n log V)
