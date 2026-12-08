// TJOI/HEOI2016 树: mark node -> range-chmax(depth) on subtree; query point -> max depth mark
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const int MAXN = 100005;
int N, Q;
vector<int> ch[MAXN];
int in_[MAXN], sz[MAXN], dep[MAXN];
int order[MAXN], ocnt;
long long *tag;

static void upd(int p, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) { if (v > tag[p]) tag[p] = v; return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) upd(p << 1, l, mid, ql, qr, v);
    if (qr > mid) upd(p << 1 | 1, mid + 1, r, ql, qr, v);
}
static long long qry(int p, int l, int r, int pos) {
    long long res = tag[p];
    if (l == r) return res;
    int mid = (l + r) >> 1;
    long long t = (pos <= mid) ? qry(p << 1, l, mid, pos) : qry(p << 1 | 1, mid + 1, r, pos);
    return t > res ? t : res;
}

int main() {
    scanf("%d %d", &N, &Q);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        ch[u].push_back(v);
    }
    // iterative preorder from root 1
    vector<int> stk;
    stk.push_back(1);
    dep[1] = 1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        in_[u] = ocnt;
        order[ocnt++] = u;
        for (int i = (int)ch[u].size() - 1; i >= 0; i--) {
            int v = ch[u][i];
            dep[v] = dep[u] + 1;
            stk.push_back(v);
        }
    }
    // compute subtree sizes by processing nodes in reverse preorder
    for (int i = 0; i < N; i++) sz[i] = 1;
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        for (size_t k = 0; k < ch[u].size(); k++) sz[in_[u]] += sz[in_[ch[u][k]]];
    }
    tag = new long long[4 * N + 5];
    for (int i = 0; i < 4 * N + 5; i++) tag[i] = 0;
    const long long MUL = N + 1;
    upd(1, 0, N - 1, in_[1], in_[1] + sz[in_[1]] - 1, (long long)dep[1] * MUL + 1);
    for (int i = 0; i < Q; i++) {
        char op[3]; int x;
        scanf("%s %d", op, &x);
        if (op[0] == 'C') {
            int p = in_[x];
            upd(1, 0, N - 1, p, p + sz[p] - 1, (long long)dep[x] * MUL + x);
        } else {
            long long v = qry(1, 0, N - 1, in_[x]);
            printf("%lld\n", v % MUL);
        }
    }
    return 0;
}
