// bzoj P2626 JZPFAR: k-th farthest point, KD-tree with best-first search.
// tie rule: equal distance -> smaller index is farther.
// key for "farther" = (dist, -index) lexicographically larger.
#include <cstdio>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

const int MAXN = 100005;
const long long INF = (long long)4e18;

int n, m;
long long px[MAXN], py[MAXN];

int idxArr[MAXN];
int nodePt[MAXN];
int lc[MAXN], rc[MAXN];
int bbMinX[MAXN], bbMaxX[MAXN], bbMinY[MAXN], bbMaxY[MAXN];
int tot = 0;

static long long sq(long long v) { return v * v; }

// maximum squared distance from (qx,qy) to the node bounding box
static long long boxDist(int id, long long qx, long long qy) {
    long long ax = bbMinX[id], bx = bbMaxX[id];
    long long ay = bbMinY[id], by = bbMaxY[id];
    long long d1 = sq(qx - ax) + sq(qy - ay);
    long long d2 = sq(qx - bx) + sq(qy - ay);
    long long d3 = sq(qx - ax) + sq(qy - by);
    long long d4 = sq(qx - bx) + sq(qy - by);
    long long r = d1;
    if (d2 > r) r = d2;
    if (d3 > r) r = d3;
    if (d4 > r) r = d4;
    return r;
}

struct cxLess {
    bool operator()(int a, int b) const { return px[a] < px[b]; }
};
struct cyLess {
    bool operator()(int a, int b) const { return py[a] < py[b]; }
};

static int build(int l, int r) {
    if (l >= r) return -1;
    int mnx = (int)px[idxArr[l]], mxx = mnx;
    int mny = (int)py[idxArr[l]], mxy = mny;
    for (int i = l + 1; i < r; i++) {
        int p = idxArr[i];
        if (px[p] < mnx) mnx = (int)px[p];
        if (px[p] > mxx) mxx = (int)px[p];
        if (py[p] < mny) mny = (int)py[p];
        if (py[p] > mxy) mxy = (int)py[p];
    }
    int id = ++tot;
    bbMinX[id] = mnx; bbMaxX[id] = mxx;
    bbMinY[id] = mny; bbMaxY[id] = mxy;
    if (r - l == 1) {
        nodePt[id] = idxArr[l];
        lc[id] = rc[id] = -1;
        return id;
    }
    int mid = (l + r) >> 1;
    if ((long long)mxx - mnx >= (long long)mxy - mny) {
        nth_element(idxArr + l, idxArr + mid, idxArr + r, cxLess());
    } else {
        nth_element(idxArr + l, idxArr + mid, idxArr + r, cyLess());
    }
    nodePt[id] = idxArr[mid];
    lc[id] = build(l, mid);
    rc[id] = build(mid + 1, r);
    return id;
}

// candidate key: (distance, -index); larger means "farther"
typedef pair<long long, int> Key;

static void query(long long qx, long long qy, int k, int *ansOut) {
    // min-heap on key: top = worst kept candidate
    priority_queue<Key, vector<Key>, greater<Key> > best;
    // max-heap on upper bound
    priority_queue<Key> stack;
    stack.push(Key(boxDist(1, qx, qy), 1));
    while (!stack.empty()) {
        long long ub = stack.top().first;
        int id = stack.top().second;
        stack.pop();
        if ((int)best.size() == k && ub < best.top().first) break;
        {
            int p = nodePt[id];
            Key key(sq(px[p] - qx) + sq(py[p] - qy), -p);
            if ((int)best.size() < k) {
                best.push(key);
            } else if (key > best.top()) {
                best.pop();
                best.push(key);
            }
        }
        if (lc[id] == -1 && rc[id] == -1) continue;
        long long need = ((int)best.size() == k) ? best.top().first : -1;
        int ch[2];
        long long cu[2];
        int cn = 0;
        if (lc[id] != -1) { ch[cn] = lc[id]; cu[cn] = boxDist(lc[id], qx, qy); cn++; }
        if (rc[id] != -1) { ch[cn] = rc[id]; cu[cn] = boxDist(rc[id], qx, qy); cn++; }
        for (int i = 0; i < cn; i++) {
            if ((int)best.size() < k || cu[i] >= need) {
                stack.push(Key(cu[i], ch[i]));
            }
        }
    }
    *ansOut = -best.top().second;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        px[i] = x; py[i] = y;
        idxArr[i - 1] = i;
    }
    build(0, n);
    if (scanf("%d", &m) != 1) return 0;
    for (int q = 0; q < m; q++) {
        long long qx, qy;
        int k;
        if (scanf("%lld %lld %d", &qx, &qy, &k) != 3) return 0;
        if (k > n) k = n;
        int ans = 0;
        query(qx, qy, k, &ans);
        printf("%d\n", ans);
    }
    return 0;
}
