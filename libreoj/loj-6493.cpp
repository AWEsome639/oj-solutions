#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char inbuf[1 << 20];
static int inpos = 0, inlen = 0;
static inline int getch() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return inbuf[inpos++];
}
static inline int nextInt() {
    int c;
    do { c = getch(); } while (c <= ' ' && c != -1);
    if (c == -1) return 0;
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = getch(); }
    return x;
}
static inline ll nextLL() {
    int c;
    do { c = getch(); } while (c <= ' ' && c != -1);
    if (c == -1) return 0;
    ll x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = getch(); }
    return x;
}

struct Edge { int u, v, w; };

struct SegPool {
    vector<int> lc, rc, cnt;
    int nodes;
    int P, K;
    SegPool(int maxNodes, int P_, int K_) : lc(maxNodes + 1, 0), rc(maxNodes + 1, 0), cnt(maxNodes + 1, 0),
                                            nodes(0), P(P_), K(K_) {}
    int makeSingleton(int pos) {
        int root = ++nodes;
        cnt[root] = 1;
        int cur = root, l = 0, r = P;
        while (r - l > 1) {
            int mid = (l + r) >> 1;
            int nxt = ++nodes;
            cnt[nxt] = 1;
            if (pos < mid) { lc[cur] = nxt; r = mid; }
            else { rc[cur] = nxt; l = mid; }
            cur = nxt;
        }
        return root;
    }
    int mergeTrees(int a, int b) {
        if (!a) return b;
        if (!b) return a;
        if (!lc[a] && !rc[a]) { cnt[a] += cnt[b]; return a; }
        lc[a] = mergeTrees(lc[a], lc[b]);
        rc[a] = mergeTrees(rc[a], rc[b]);
        cnt[a] = cnt[lc[a]] + cnt[rc[a]];
        return a;
    }
    int prefixCount(int root, int t) const {
        if (!root || t <= 0) return 0;
        if (t >= K) return cnt[root];
        int node = root, res = 0;
        int bit = P >> 1;
        while (node && bit) {
            if (t & bit) {
                res += cnt[lc[node]];
                node = rc[node];
            } else {
                node = lc[node];
            }
            bit >>= 1;
        }
        return res;
    }
    void twoPrefix(int root, int t1, int t2, int &r1, int &r2) const {
        if (!root) { r1 = r2 = 0; return; }
        if (t1 <= 0) {
            r1 = 0;
            r2 = (t2 >= K) ? cnt[root] : prefixCount(root, t2);
            return;
        }
        if (t2 >= K) {
            r2 = cnt[root];
            r1 = (t1 >= K) ? cnt[root] : prefixCount(root, t1);
            return;
        }
        if (t1 == t2) { r1 = r2 = prefixCount(root, t1); return; }
        int diff = t1 ^ t2;
        int splitBit = 1;
        while ((splitBit << 1) <= diff) splitBit <<= 1;
        int bit = P >> 1;
        int node = root, common = 0;
        while (bit > splitBit && node) {
            if (t1 & bit) { common += cnt[lc[node]]; node = rc[node]; }
            else node = lc[node];
            bit >>= 1;
        }
        int n1 = node, n2 = node, b = bit;
        int a1 = common, a2 = common;
        while (b && (n1 || n2)) {
            if (n1) {
                if (t1 & b) { a1 += cnt[lc[n1]]; n1 = rc[n1]; }
                else n1 = lc[n1];
            }
            if (n2) {
                if (t2 & b) { a2 += cnt[lc[n2]]; n2 = rc[n2]; }
                else n2 = lc[n2];
            }
            b >>= 1;
        }
        r1 = a1; r2 = a2;
    }
};

int main() {
    int n = nextInt();
    int m = nextInt();
    ll L = nextLL();
    if (n <= 0) return 0;
    vector<int> color(n + 1);
    vector<int> all;
    all.reserve(n);
    for (int i = 1; i <= n; ++i) { color[i] = nextInt(); all.push_back(color[i]); }
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        edges[i].u = nextInt();
        edges[i].v = nextInt();
        edges[i].w = nextInt();
    }
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int K = (int)all.size();
    int P = 1;
    while (P < K) P <<= 1;
    int depth = 0;
    while ((1 << depth) < P) ++depth;
    int maxNodes = n * (depth + 3) + 10;
    SegPool seg(maxNodes, P, K);

    vector<int> rankOf(n + 1);
    vector<int> loSplit(K), hiStart(K);
    for (int r = 0; r < K; ++r) {
        ll v = all[r];
        loSplit[r] = (int)(upper_bound(all.begin(), all.end(), (int)max(-1000000000LL, v - L)) - all.begin());
        hiStart[r] = (int)(lower_bound(all.begin(), all.end(), (int)min(1000000000LL, v + L)) - all.begin());
    }

    vector<int> parent(n + 1), root(n + 1, 0);
    vector<vector<int> > elems(n + 1);
    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
        rankOf[i] = (int)(lower_bound(all.begin(), all.end(), color[i]) - all.begin());
        root[i] = seg.makeSingleton(rankOf[i]);
        elems[i].push_back(rankOf[i]);
    }

    ll ans = 0;
    for (int ei = 0; ei < m; ++ei) {
        int a = edges[ei].u, b = edges[ei].v;
        while (parent[a] != a) { parent[a] = parent[parent[a]]; a = parent[a]; }
        while (parent[b] != b) { parent[b] = parent[parent[b]]; b = parent[b]; }
        if (a == b) continue;
        if (elems[a].size() > elems[b].size()) swap(a, b);
        int bigRoot = root[b];
        int bigSize = (int)elems[b].size();
        ll add = 0;
        for (size_t i = 0; i < elems[a].size(); ++i) {
            int r = elems[a][i];
            int lowCnt, lessHigh;
            seg.twoPrefix(bigRoot, loSplit[r], hiStart[r], lowCnt, lessHigh);
            int highCnt = bigSize - lessHigh;
            add += lowCnt + highCnt;
        }
        ans += add * (ll)edges[ei].w;
        root[b] = seg.mergeTrees(root[b], root[a]);
        root[a] = 0;
        elems[b].insert(elems[b].end(), elems[a].begin(), elems[a].end());
        vector<int>().swap(elems[a]);
        parent[a] = b;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O((n+m) log n + n log^2 n), Memory: O(n log n + m)
