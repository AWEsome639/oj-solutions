// LOJ 2018 「AHOI/HNOI2017」单旋
// 关键: 单旋最小值到根后，只有三条东西变化:
//   1) 深度: x(最小值) → 1；键 >= key(parent(x)) 的全部 +1；key(parent(x)) 与 x 之间的不变
//   2) 边: x.right = 旧根, 旧根父 = x, x 成为根, parent(x).left = 原 x.right
//   3) 删除根后再整体 -1
// 用离线压缩 + 树状数组区间加 / 单点查维护深度，显式维护 parent/left/right。
#include <cstdio>
#include <cstring>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

static const int MAXM = 100005;
static int bit[MAXM + 2], N;

static void bitAdd(int i, int v) {  // 1-based
    for (; i <= N; i += i & -i) bit[i] += v;
}
static int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}
static void rangeAdd(int l, int r, int v) {  // 1-based inclusive
    if (l > r) return;
    bitAdd(l, v);
    if (r + 1 <= N) bitAdd(r + 1, -v);
}
static int pointGet(int i) { return bitSum(i); }

int main() {
    int m;
    if (scanf("%d", &m) != 1) return 0;
    vector<int> op(m), kval(m, 0);
    vector<int> keys;
    keys.reserve(m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &op[i]);
        if (op[i] == 1) {
            scanf("%d", &kval[i]);
            keys.push_back(kval[i]);
        }
    }
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    N = (int)keys.size();
    auto idxOf = [&](int key) {
        return int(lower_bound(keys.begin(), keys.end(), key) - keys.begin()) + 1;  // 1-based
    };
    vector<int> par(N + 1, 0), lc(N + 1, 0), rc(N + 1, 0);
    vector<char> used(N + 1, 0);
    set<int> alive;  // 存 1-based 压缩下标
    int root = 0;

    for (int i = 0; i < m; i++) {
        int c = op[i];
        if (c == 1) {
            int key = kval[i];
            int id = idxOf(key);
            if (root == 0) {
                root = id;
                used[id] = 1;
                alive.insert(id);
                rangeAdd(id, id, 1);
                printf("1\n");
                continue;
            }
            // 前驱 / 后继
            auto it = alive.lower_bound(id);
            int pred = 0, succ = 0;
            if (it != alive.end()) succ = *it;
            if (it != alive.begin()) { auto jt = it; --jt; pred = *jt; }
            int p = 0;
            if (pred && succ) p = (pointGet(pred) > pointGet(succ)) ? pred : succ;
            else p = pred ? pred : succ;
            int d = pointGet(p) + 1;
            used[id] = 1;
            par[id] = p;
            if (id < p) lc[p] = id; else rc[p] = id;
            alive.insert(id);
            rangeAdd(id, id, d - pointGet(id));  // 该下标此前可能被整体 -1 污染过，必须置为 d
            printf("%d\n", d);
        } else if (c == 2 || c == 4) {
            int x = *alive.begin();
            int dep = pointGet(x);
            printf("%d\n", dep);
            // 单旋 x 到根
            if (x != root) {
                int p = par[x];
                int R = rc[x];
                int v0 = root;
                // 深度: key >= key(p) 的 +1
                rangeAdd(p, N, 1);
                // x 置 1
                int cur = pointGet(x);
                rangeAdd(x, x, 1 - cur);
                // 结构
                rc[x] = v0;
                par[v0] = x;
                par[x] = 0;
                root = x;
                lc[p] = R;
                if (R) par[R] = p;
            }
            if (c == 4) {
                // 删除根
                int nr = rc[root];
                if (nr) par[nr] = 0;
                alive.erase(alive.find(root));
                root = nr;
                // 所有剩余 -1
                if (!alive.empty()) rangeAdd(1, N, -1);
            }
        } else {  // c == 3 || c == 5  单旋最大值
            int x = *alive.rbegin();
            int dep = pointGet(x);
            printf("%d\n", dep);
            if (x != root) {
                int p = par[x];
                int R = lc[x];
                int v0 = root;
                rangeAdd(1, p, 1);  // key <= key(p) 的 +1
                int cur = pointGet(x);
                rangeAdd(x, x, 1 - cur);
                lc[x] = v0;
                par[v0] = x;
                par[x] = 0;
                root = x;
                rc[p] = R;
                if (R) par[R] = p;
            }
            if (c == 5) {
                int nl = lc[root];
                if (nl) par[nl] = 0;
                alive.erase(alive.find(root));
                root = nl;
                if (!alive.empty()) rangeAdd(1, N, -1);
            }
        }
    }
    return 0;
}
