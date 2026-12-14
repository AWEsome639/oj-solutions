#include <bits/stdc++.h>
using namespace std;

const int BITS = 17;

struct Trie {
    int ch[2];
};

static vector<Trie> tr;

static int newNode() {
    Trie t;
    t.ch[0] = t.ch[1] = 0;
    tr.push_back(t);
    return (int)tr.size() - 1;
}

static void insert(int root, int x) {
    int o = root;
    for (int b = BITS - 1; b >= 0; --b) {
        int c = (x >> b) & 1;
        if (!tr[o].ch[c]) tr[o].ch[c] = newNode();
        o = tr[o].ch[c];
    }
}

static int maxXor(int root, int x) {
    int o = root, res = 0;
    for (int b = BITS - 1; b >= 0; --b) {
        int c = (x >> b) & 1;
        if (tr[o].ch[c ^ 1]) {
            res |= (1 << b);
            o = tr[o].ch[c ^ 1];
        } else {
            o = tr[o].ch[c];
        }
    }
    return res;
}

int main() {
    int n;
    scanf("%d", &n);
    static char s[100005];
    scanf("%s", s);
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
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (rk[i] == n - 1) { k = 0; continue; }
        int j = sa[rk[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        h[rk[i]] = k;
        if (k) --k;
    }

    vector<int> parent(n), root(n);
    vector<vector<int> > ws(n);
    tr.reserve(n * BITS + 5);
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        root[i] = newNode();
        insert(root[i], w[sa[i]]);
        ws[i].push_back(w[sa[i]]);
    }

    function<int(int)> find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };

    vector<int> order(n - 1);
    for (int i = 0; i < n - 1; ++i) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) { return h[a] > h[b]; });

    long long ans = 0;
    for (int oi = 0; oi < n - 1; ++oi) {
        int e = order[oi];
        int a = find(e), b = find(e + 1);
        if (a == b) continue;
        if (ws[a].size() < ws[b].size()) swap(a, b);
        for (size_t i = 0; i < ws[b].size(); ++i) {
            int x = ws[b][i];
            ans = max(ans, (long long)h[e] + maxXor(root[a], x));
        }
        for (size_t i = 0; i < ws[b].size(); ++i) {
            insert(root[a], ws[b][i]);
            ws[a].push_back(ws[b][i]);
        }
        parent[b] = a;
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log^2 n + n log n log W), Memory: O(n log W)
