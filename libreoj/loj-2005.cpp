// LOJ 2005 「SDOI2017」相关分析
// 线段树维护 sum x, sum y, sum x^2, sum y^2, sum xy
// 操作2: 区间加 (S,T)；操作3: 区间置 x_i=S+i, y_i=T+i
// 询问 a = (n*sumxy - sumx*sumy) / (n*sumx^2 - sumx^2)，用 __int128 防溢出
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef __int128 i128;

static const int MAXN = 100005;
static int n;
static ll sx[MAXN << 2], sy[MAXN << 2];
static i128 sx2[MAXN << 2], sy2[MAXN << 2], sxy[MAXN << 2];
static int lzType[MAXN << 2];  // 0 无, 1 加, 2 赋值
static ll lzS[MAXN << 2], lzT[MAXN << 2];
static ll p1[MAXN], p2[MAXN];  // sum i, sum i^2

static inline ll sumi(int l, int r) { return p1[r] - p1[l - 1]; }
static inline ll sumi2(int l, int r) { return p2[r] - p2[l - 1]; }

static void applySet(int node, int l, int r, ll S, ll T) {
    ll cnt = r - l + 1;
    ll si = sumi(l, r);
    i128 si2 = sumi2(l, r);
    sx[node] = cnt * S + si;
    sy[node] = cnt * T + si;
    sx2[node] = (i128)cnt * S * S + (i128)2 * S * si + si2;
    sy2[node] = (i128)cnt * T * T + (i128)2 * T * si + si2;
    sxy[node] = (i128)cnt * S * T + (i128)(S + T) * si + si2;
    lzType[node] = 2;
    lzS[node] = S;
    lzT[node] = T;
}
static void applyAdd(int node, int l, int r, ll S, ll T) {
    ll cnt = r - l + 1;
    i128 ox = sx[node], oy = sy[node];
    sx2[node] += (i128)2 * S * ox + (i128)cnt * S * S;
    sy2[node] += (i128)2 * T * oy + (i128)cnt * T * T;
    sxy[node] += (i128)S * oy + (i128)T * ox + (i128)cnt * S * T;
    sx[node] += cnt * S;
    sy[node] += cnt * T;
    if (lzType[node] == 2) { lzS[node] += S; lzT[node] += T; }
    else { lzType[node] = 1; lzS[node] += S; lzT[node] += T; }
}
static void pushdown(int node, int l, int r) {
    if (lzType[node] == 0) return;
    int mid = (l + r) >> 1;
    if (lzType[node] == 2) {
        applySet(node << 1, l, mid, lzS[node], lzT[node]);
        applySet(node << 1 | 1, mid + 1, r, lzS[node], lzT[node]);
    } else {
        applyAdd(node << 1, l, mid, lzS[node], lzT[node]);
        applyAdd(node << 1 | 1, mid + 1, r, lzS[node], lzT[node]);
    }
    lzType[node] = 0;
    lzS[node] = lzT[node] = 0;
}

static ll q0[MAXN << 2], q1[MAXN << 2];  // 临时: sumx, sumy 查询用数组直接读
// 查询返回 5 个量
struct Node { ll sx, sy; i128 sx2, sy2, sxy; };

static void upd(int node, int l, int r, int ql, int qr, int type, ll S, ll T) {
    if (ql <= l && r <= qr) {
        if (type == 3) applySet(node, l, r, S, T);
        else applyAdd(node, l, r, S, T);
        return;
    }
    pushdown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) upd(node << 1, l, mid, ql, qr, type, S, T);
    if (qr > mid) upd(node << 1 | 1, mid + 1, r, ql, qr, type, S, T);
    sx[node] = sx[node << 1] + sx[node << 1 | 1];
    sy[node] = sy[node << 1] + sy[node << 1 | 1];
    sx2[node] = sx2[node << 1] + sx2[node << 1 | 1];
    sy2[node] = sy2[node << 1] + sy2[node << 1 | 1];
    sxy[node] = sxy[node << 1] + sxy[node << 1 | 1];
}

static Node query(int node, int l, int r, int ql, int qr) {
    Node res;
    res.sx = res.sy = 0;
    res.sx2 = res.sy2 = res.sxy = 0;
    if (ql <= l && r <= qr) {
        res.sx = sx[node]; res.sy = sy[node];
        res.sx2 = sx2[node]; res.sy2 = sy2[node]; res.sxy = sxy[node];
        return res;
    }
    pushdown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) {
        Node a = query(node << 1, l, mid, ql, qr);
        res.sx += a.sx; res.sy += a.sy; res.sx2 += a.sx2; res.sy2 += a.sy2; res.sxy += a.sxy;
    }
    if (qr > mid) {
        Node a = query(node << 1 | 1, mid + 1, r, ql, qr);
        res.sx += a.sx; res.sy += a.sy; res.sx2 += a.sx2; res.sy2 += a.sy2; res.sxy += a.sxy;
    }
    return res;
}

static void build(int node, int l, int r, ll *X, ll *Y) {
    lzType[node] = 0; lzS[node] = lzT[node] = 0;
    if (l == r) {
        ll x = X[l], y = Y[l];
        sx[node] = x; sy[node] = y;
        sx2[node] = (i128)x * x; sy2[node] = (i128)y * y; sxy[node] = (i128)x * y;
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid, X, Y);
    build(node << 1 | 1, mid + 1, r, X, Y);
    sx[node] = sx[node << 1] + sx[node << 1 | 1];
    sy[node] = sy[node << 1] + sy[node << 1 | 1];
    sx2[node] = sx2[node << 1] + sx2[node << 1 | 1];
    sy2[node] = sy2[node << 1] + sy2[node << 1 | 1];
    sxy[node] = sxy[node << 1] + sxy[node << 1 | 1];
}

static ll X[MAXN], Y[MAXN];

int main() {
    int m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%lld", &X[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &Y[i]);
    for (int i = 1; i <= n; i++) {
        p1[i] = p1[i - 1] + i;
        p2[i] = p2[i - 1] + (ll)i * i;
    }
    build(1, 1, n, X, Y);
    while (m--) {
        int op, L, R;
        ll S = 0, T = 0;
        scanf("%d %d %d", &op, &L, &R);
        if (op == 1) {
            Node r = query(1, 1, n, L, R);
            ll cnt = R - L + 1;
            i128 num = (i128)cnt * r.sxy - (i128)r.sx * r.sy;
            i128 den = (i128)cnt * r.sx2 - (i128)r.sx * r.sx;
            long double res = (long double)num / (long double)den;
            printf("%.10Lf\n", res);
        } else {
            scanf("%lld %lld", &S, &T);
            upd(1, 1, n, L, R, op, S, T);
        }
    }
    return 0;
}
