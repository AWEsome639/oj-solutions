// SCOI2015 情报传递: offline sort by day-C threshold + euler BIT for path sums
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const int MAXN = 200005;
int n, q;
vector<int> ch[MAXN];
int in_[MAXN], out_[MAXN], dep_[MAXN], sz_[MAXN];
int up[19][MAXN];
int ord[MAXN];
static int bit[2 * MAXN + 5];
static int sday[MAXN];
static bool added[MAXN];
int root;

inline void bitAdd(int i, int v) { for (i++; i <= 2 * n + 3; i += i & (-i)) bit[i] += v; }
inline int bitSum(int i) { int s = 0; for (i++; i > 0; i -= i & (-i)) s += bit[i]; return s; }

struct Query { int hi, x, y, c, idx; };
bool cmpQ(const Query &a, const Query &b) { return a.hi < b.hi; }

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int p; scanf("%d", &p);
        if (p == 0) root = i; else ch[p].push_back(i);
    }
    scanf("%d", &q);
    vector<Query> qs;
    vector<int> ansLen, ansCnt;
    vector<pair<int,int> > starts;  // (sday, node)
    for (int t = 1; t <= q; t++) {
        int k; scanf("%d", &k);
        if (k == 1) {
            int x, y, c; scanf("%d %d %d", &x, &y, &c);
            Query qu; qu.hi = t - c - 1; qu.x = x; qu.y = y; qu.c = c; qu.idx = (int)qs.size();
            qs.push_back(qu);
        } else {
            int T; scanf("%d", &T);
            if (!sday[T]) { sday[T] = t; starts.push_back(make_pair(t, T)); }
        }
    }
    // euler tour (preorder), subtree sizes, in/out
    int cnt = 0;
    {
        vector<int> stk;
        stk.push_back(root);
        dep_[root] = 0; up[0][root] = 0;
        while (!stk.empty()) {
            int u = stk.back(); stk.pop_back();
            in_[u] = cnt;
            ord[cnt++] = u;
            for (int i = (int)ch[u].size() - 1; i >= 0; i--) {
                int v = ch[u][i];
                dep_[v] = dep_[u] + 1; up[0][v] = u;
                stk.push_back(v);
            }
        }
        for (int i = 0; i < n; i++) sz_[i] = 1;
        for (int i = n - 1; i >= 0; i--) {
            int u = ord[i];
            for (size_t k = 0; k < ch[u].size(); k++) sz_[in_[u]] += sz_[in_[ch[u][k]]];
        }
        for (int u = 1; u <= n; u++) out_[u] = in_[u] + sz_[in_[u]];
    }
    for (int k = 1; k < 19; k++) for (int v = 1; v <= n; v++) up[k][v] = up[k-1][up[k-1][v]];
    sort(qs.begin(), qs.end(), cmpQ);
    sort(starts.begin(), starts.end());
    int sp = 0;
    vector<int> res((int)qs.size());
    vector<int> len((int)qs.size());
    // precompute path length for each query
    for (size_t i = 0; i < qs.size(); i++) {
        int a = qs[i].x, b = qs[i].y;
        int oa = a, ob = b;
        if (dep_[a] < dep_[b]) swap(a, b);
        int diff = dep_[a] - dep_[b];
        for (int k = 18; k >= 0; k--) if ((diff >> k) & 1) a = up[k][a];
        int l;
        if (a == b) l = a;
        else { for (int k = 18; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; } l = up[0][a]; }
        len[i] = dep_[oa] + dep_[ob] - 2 * dep_[l] + 1;
        qs[i].c = l;  // reuse field to store lca
    }
    for (size_t i = 0; i < qs.size(); i++) {
        while (sp < (int)starts.size() && starts[sp].first <= qs[i].hi) {
            int v = starts[sp].second;
            if (!added[v]) { added[v] = true; bitAdd(in_[v], 1); bitAdd(out_[v], -1); }
            sp++;
        }
        int u = qs[i].x, v = qs[i].y, l = qs[i].c;
        int s = bitSum(in_[u]) + bitSum(in_[v]) - 2 * bitSum(in_[l]) + (added[l] ? 1 : 0);
        res[i] = s;
    }
    // output in original order
    vector<int> outLen(qs.size()), outCnt(qs.size());
    for (size_t i = 0; i < qs.size(); i++) { outLen[qs[i].idx] = len[i]; outCnt[qs[i].idx] = res[i]; }
    for (size_t i = 0; i < qs.size(); i++) printf("%d %d\n", outLen[i], outCnt[i]);
    return 0;
}
