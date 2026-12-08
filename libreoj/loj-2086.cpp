// NOI2016 区间: sort by length, sliding window + segtree(range add, global max)
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
const int MAXN = 500005;
int n, m;
int L[MAXN], R[MAXN];
int id[MAXN];
int xs[MAXN * 2], K;
int *mx, *lz;

inline void build(int p, int l, int r) {
    mx[p] = lz[p] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(p << 1, l, mid); build(p << 1 | 1, mid + 1, r);
}
inline void add(int p, int v) { mx[p] += v; lz[p] += v; }
inline void push(int p) { if (lz[p]) { add(p << 1, lz[p]); add(p << 1 | 1, lz[p]); lz[p] = 0; } }
void upd(int p, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { add(p, v); return; }
    push(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) upd(p << 1, l, mid, ql, qr, v);
    if (qr > mid) upd(p << 1 | 1, mid + 1, r, ql, qr, v);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}

static char buf[1 << 25];
static int rd_int() {
    static int p = -1, len = -1;
    if (p < 0) { len = (int)fread(buf, 1, sizeof(buf), stdin); p = 0; }
    int x = 0;
    while (p < len && (buf[p] < '0' || buf[p] > '9')) p++;
    while (p < len && buf[p] >= '0' && buf[p] <= '9') { x = x * 10 + (buf[p] - '0'); p++; }
    return x;
}

int main() {
    n = rd_int(); m = rd_int();
    for (int i = 0; i < n; i++) {
        L[i] = rd_int(); R[i] = rd_int();
        xs[2 * i] = L[i]; xs[2 * i + 1] = R[i];
        id[i] = i;
    }
    sort(id, id + n, [](int a, int b) { return (R[a] - L[a]) < (R[b] - L[b]); });
    sort(xs, xs + 2 * n);
    K = unique(xs, xs + 2 * n) - xs;
    mx = new int[4 * K + 5];
    lz = new int[4 * K + 5];
    build(1, 0, K - 1);
    int ans = 0x7fffffff;
    int l = 0;
    for (int r = 0; r < n; r++) {
        int a = id[r];
        int ql = lower_bound(xs, xs + K, L[a]) - xs;
        int qr = lower_bound(xs, xs + K, R[a]) - xs;
        upd(1, 0, K - 1, ql, qr, 1);
        while (mx[1] >= m) {
            int b = id[l];
            int len = (R[id[r]] - L[id[r]]) - (R[b] - L[b]);
            if (len < ans) ans = len;
            int pl = lower_bound(xs, xs + K, L[b]) - xs;
            int pr = lower_bound(xs, xs + K, R[b]) - xs;
            upd(1, 0, K - 1, pl, pr, -1);
            l++;
        }
    }
    printf("%d\n", ans == 0x7fffffff ? -1 : ans);
    return 0;
}
