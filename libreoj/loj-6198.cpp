#include <bits/stdc++.h>
using namespace std;

static const int BITS = 17;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char s[100005];
    if (scanf("%s", s) != 1) return 0;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) scanf("%d", &w[i]);

    if (n <= 1) { printf("0\n"); return 0; }

    vector<int> sa(n), rk(n), tmp(n);
    for (int i = 0; i < n; ++i) { sa[i] = i; rk[i] = (unsigned char)s[i]; }
    for (int k = 1; k < n; k <<= 1) {
        sort(sa.begin(), sa.end(), [&](int a, int b) {
            if (rk[a] != rk[b]) return rk[a] < rk[b];
            int ra = a + k < n ? rk[a + k] : -1;
            int rb = b + k < n ? rk[b + k] : -1;
            return ra < rb;
        });
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1], b = sa[i];
            bool eq = (rk[a] == rk[b]);
            int ra = a + k < n ? rk[a + k] : -1;
            int rb = b + k < n ? rk[b + k] : -1;
            tmp[b] = tmp[a] + (eq && ra == rb ? 0 : 1);
        }
        rk = tmp;
        if (rk[sa[n - 1]] == n - 1) break;
    }

    vector<int> h(n - 1);
    int kk = 0;
    for (int i = 0; i < n; ++i) {
        if (rk[i] == n - 1) { kk = 0; continue; }
        int j = sa[rk[i] + 1];
        while (i + kk < n && j + kk < n && s[i + kk] == s[j + kk]) ++kk;
        h[rk[i]] = kk;
        if (kk) --kk;
    }

    int maxNodes = n * (BITS + 1) + 10;
    vector<int> ch0(maxNodes), ch1(maxNodes);
    int tot = 0;
    vector<int> freeList;
    freeList.reserve(n);

    vector<vector<int> > nodeList(n), elems(n);
    vector<int> parent(n), root(n);
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        // create root of this component's trie
        int id;
        if (!freeList.empty()) { id = freeList.back(); freeList.pop_back(); }
        else id = ++tot;
        ch0[id] = ch1[id] = 0;
        nodeList[i].push_back(id);
        root[i] = id;
        elems[i].push_back(w[sa[i]]);
        // insert the single value
        int o = id, x = w[sa[i]];
        for (int b = BITS - 1; b >= 0; --b) {
            int c = (x >> b) & 1;
            int nxt = c ? ch1[o] : ch0[o];
            if (!nxt) {
                int nid;
                if (!freeList.empty()) { nid = freeList.back(); freeList.pop_back(); }
                else nid = ++tot;
                ch0[nid] = ch1[nid] = 0;
                nodeList[i].push_back(nid);
                nxt = nid;
                if (c) ch1[o] = nxt; else ch0[o] = nxt;
            }
            o = nxt;
        }
    }

    vector<int> order(n - 1);
    for (int i = 0; i < n - 1; ++i) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) { return h[a] > h[b]; });

    long long ans = 0;
    for (int oi = 0; oi < n - 1; ++oi) {
        int e = order[oi];
        int a = e, b = e + 1;
        while (parent[a] != a) { parent[a] = parent[parent[a]]; a = parent[a]; }
        while (parent[b] != b) { parent[b] = parent[parent[b]]; b = parent[b]; }
        if (a == b) continue;
        if (elems[a].size() < elems[b].size()) swap(a, b);
        // free all trie nodes of the smaller component; they will be reused
        for (size_t i = 0; i < nodeList[b].size(); ++i) freeList.push_back(nodeList[b][i]);
        vector<int>().swap(nodeList[b]);
        // query against larger component's trie
        for (size_t i = 0; i < elems[b].size(); ++i) {
            int x = elems[b][i];
            int o = root[a], res = 0;
            for (int bit = BITS - 1; bit >= 0; --bit) {
                int c = (x >> bit) & 1;
                int want = c ^ 1;
                int nxt = want ? ch1[o] : ch0[o];
                if (nxt) {
                    res |= (1 << bit);
                    o = nxt;
                } else {
                    o = c ? ch1[o] : ch0[o];
                }
            }
            ans = max(ans, (long long)h[e] + res);
        }
        // insert all values of smaller component into larger trie
        for (size_t i = 0; i < elems[b].size(); ++i) {
            int x = elems[b][i];
            int o = root[a];
            for (int bit = BITS - 1; bit >= 0; --bit) {
                int c = (x >> bit) & 1;
                int nxt = c ? ch1[o] : ch0[o];
                if (!nxt) {
                    int nid;
                    if (!freeList.empty()) { nid = freeList.back(); freeList.pop_back(); }
                    else nid = ++tot;
                    ch0[nid] = ch1[nid] = 0;
                    nodeList[a].push_back(nid);
                    nxt = nid;
                    if (c) ch1[o] = nxt; else ch0[o] = nxt;
                }
                o = nxt;
            }
            elems[a].push_back(x);
        }
        vector<int>().swap(elems[b]);
        root[b] = 0;
        parent[b] = a;
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log^2 n + n log n log W), Memory: O(n log W)
