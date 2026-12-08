// LOJ 2043 「CQOI2016」K 远点对
// KD-tree + 大小为 2K 的小根堆：每个点查询其 K 远点，全局第 2K 大有序距离 = 第 K 大无序点对距离
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;
typedef unsigned long long ull;

static int n, K;
static int px[100005], py[100005];
static int lc[100005], rc[100005];
static int mnx[100005], mxx[100005], mny[100005], mxy[100005];
static int *ordarr;
static int curDim;

static inline bool cmpIdx(int a, int b) {
    if (curDim == 0) { if (px[a] != px[b]) return px[a] < px[b]; return a < b; }
    if (py[a] != py[b]) return py[a] < py[b];
    return a < b;
}

static int build(int lo, int hi) {
    if (lo >= hi) return -1;
    int miX = px[ordarr[lo]], maX = miX, miY = py[ordarr[lo]], maY = miY;
    for (int i = lo + 1; i < hi; i++) {
        int u = ordarr[i];
        if (px[u] < miX) miX = px[u]; if (px[u] > maX) maX = px[u];
        if (py[u] < miY) miY = py[u]; if (py[u] > maY) maY = py[u];
    }
    long long sx = (long long)maX - miX, sy = (long long)maY - miY;
    curDim = (sx >= sy) ? 0 : 1;
    int mid = (lo + hi) >> 1;
    nth_element(ordarr + lo, ordarr + mid, ordarr + hi, cmpIdx);
    int u = ordarr[mid];
    mnx[u] = miX; mxx[u] = maX; mny[u] = miY; mxy[u] = maY;
    lc[u] = build(lo, mid);
    rc[u] = build(mid + 1, hi);
    return u;
}

static int stackArr[200005];

int main() {
    if (scanf("%d %d", &n, &K) != 2) return 0;
    ordarr = (int *)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) { scanf("%d %d", &px[i], &py[i]); ordarr[i] = i; }
    if (n <= 1) { printf("0\n"); return 0; }
    int root = build(0, n);
    // cap = min(2K, n*(n-1)) ordered distances available
    long long avail = (long long)n * (n - 1);
    int cap = (int)min((long long)(2 * K), avail);
    priority_queue<ull, vector<ull>, greater<ull> > heap;
    for (int i = 0; i < n; i++) {
        int top = 0;
        stackArr[top++] = root;
        const long long qx = px[i], qy = py[i];
        while (top) {
            int u = stackArr[--top];
            // bound: squared max distance from q to box of u
            ull bx = max((ull)(qx > mnx[u] ? qx - mnx[u] : mnx[u] - qx), (ull)(qx > mxx[u] ? qx - mxx[u] : mxx[u] - qx));
            ull by = max((ull)(qy > mny[u] ? qy - mny[u] : mny[u] - qy), (ull)(qy > mxy[u] ? qy - mxy[u] : mxy[u] - qy));
            ull ub = bx * bx + by * by;
            if ((int)heap.size() >= cap && ub <= heap.top()) continue;
            if (u != i) {
                long long dx = qx - px[u], dy = qy - py[u];
                ull d = (ull)(dx * dx + dy * dy);
                if ((int)heap.size() < cap) heap.push(d);
                else if (d > heap.top()) { heap.pop(); heap.push(d); }
            }
            int a = lc[u], b = rc[u];
            if (a < 0 && b < 0) continue;
            ull ua = 0, ub2 = 0;
            if (a >= 0) {
                ull x1 = max((ull)(qx > mnx[a] ? qx - mnx[a] : mnx[a] - qx), (ull)(qx > mxx[a] ? qx - mxx[a] : mxx[a] - qx));
                ull y1 = max((ull)(qy > mny[a] ? qy - mny[a] : mny[a] - qy), (ull)(qy > mxy[a] ? qy - mxy[a] : mxy[a] - qy));
                ua = x1 * x1 + y1 * y1;
            } else ua = 0;
            if (b >= 0) {
                ull x1 = max((ull)(qx > mnx[b] ? qx - mnx[b] : mnx[b] - qx), (ull)(qx > mxx[b] ? qx - mxx[b] : mxx[b] - qx));
                ull y1 = max((ull)(qy > mny[b] ? qy - mny[b] : mny[b] - qy), (ull)(qy > mxy[b] ? qy - mxy[b] : mxy[b] - qy));
                ub2 = x1 * x1 + y1 * y1;
            } else ub2 = 0;
            ull th = ((int)heap.size() >= cap) ? heap.top() : 0;
            // push larger bound first is wrong for a stack; we want larger popped first => pushed last
            if (a >= 0 && ((int)heap.size() < cap || ua > th)) {
                if (b >= 0 && ((int)heap.size() < cap || ub2 > th)) {
                    if (ua >= ub2) { stackArr[top++] = b; stackArr[top++] = a; }
                    else { stackArr[top++] = a; stackArr[top++] = b; }
                } else stackArr[top++] = a;
            } else if (b >= 0 && ((int)heap.size() < cap || ub2 > th)) stackArr[top++] = b;
        }
    }
    printf("%llu\n", heap.top());
    return 0;
}
