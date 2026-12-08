#include <cstdio>
#include <algorithm>
using namespace std;
static const int MAXN = 100005;
static int n, m;
static int A[MAXN];
static char C[MAXN];
static int g[MAXN];
static int M;                 // 2n
static int cz[MAXN * 8], cy[MAXN * 8];
static int X[MAXN * 2];       // base doubled array
static int Y[MAXN * 2];

static void build(int p, int l, int r) {
    if (l == r) { cz[p] = (X[l] == 0); cy[p] = Y[l]; return; }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid); build(p << 1 | 1, mid + 1, r);
    cz[p] = cz[p << 1] + cz[p << 1 | 1];
    cy[p] = cy[p << 1] + cy[p << 1 | 1];
}
static void upd(int p, int l, int r, int pos) {
    if (l == r) { cz[p] = (X[l] == 0); cy[p] = Y[l]; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) upd(p << 1, l, mid, pos); else upd(p << 1 | 1, mid + 1, r, pos);
    cz[p] = cz[p << 1] + cz[p << 1 | 1];
    cy[p] = cy[p << 1] + cy[p << 1 | 1];
}
static int findZero(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql || cz[p] == 0) return -1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int res = findZero(p << 1, l, mid, ql, qr);
    if (res != -1) return res;
    return findZero(p << 1 | 1, mid + 1, r, ql, qr);
}
static int findNotZero(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return -1;
    int len = r - l + 1;
    if (cz[p] == len) return -1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int res = findNotZero(p << 1, l, mid, ql, qr);
    if (res != -1) return res;
    return findNotZero(p << 1 | 1, mid + 1, r, ql, qr);
}
static int findY(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql || cy[p] == 0) return -1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int res = findY(p << 1, l, mid, ql, qr);
    if (res != -1) return res;
    return findY(p << 1 | 1, mid + 1, r, ql, qr);
}
static inline int calcG(int i) {
    int prev = (i - 1 + n) % n;
    if (C[i] == '+') return (A[i] + A[prev]) % 10;
    return (A[i] * A[prev]) % 10;
}
static void setG(int pos, int val) {
    g[pos] = val;
    for (int t = 0; t < 2; t++) {
        int a = pos + t * n;
        X[a] = val;
        upd(1, 0, M - 1, a);
        if (a + 1 < M) { Y[a + 1] = (X[a + 1] == 0 && X[a] != 0); upd(1, 0, M - 1, a + 1); }
        Y[a] = (a > 0 && X[a] == 0 && X[a - 1] != 0);
        upd(1, 0, M - 1, a);
    }
}
static int pos_, s_, e_;
static inline bool check(int d) {
    int s = pos_ + d, e = pos_ + n - d;
    if (s > e) return false;
    int j = -1;
    if (d == 1) {
        int jj = pos_ + 1;
        bool yfix = (g[jj % n] == 0 && A[pos_] != 0);
        if (yfix) j = jj;
        else if (jj + 1 <= e) j = findY(1, 0, M - 1, jj + 1, e);
    } else {
        j = findY(1, 0, M - 1, s, e);
    }
    if (j < 0) return false;
    if (d == 1) {
        int f = findNotZero(1, 0, M - 1, j, e);
        if (f >= 0) return true;
        return A[pos_] != 0;   // X[e+1] == X[pos+n] uses overridden A[pos]
    }
    int lim = e + 1;
    if (lim >= M) lim = M - 1;
    int f = findNotZero(1, 0, M - 1, j, lim);
    return f >= 0;
}
int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) {
        int num; char opt[4];
        scanf("%d %s", &num, opt);
        A[i] = num; C[i] = opt[0];
    }
    for (int i = 0; i < n; i++) g[i] = calcG(i);
    M = 2 * n;
    for (int i = 0; i < M; i++) X[i] = g[i % n];
    for (int i = 0; i < M; i++) Y[i] = (i > 0 && X[i] == 0 && X[i - 1] != 0);
    build(1, 0, M - 1);
    long long totalZero = 0;
    for (int i = 0; i < n; i++) if (g[i] == 0) totalZero++;
    for (int q = 0; q < m; q++) {
        int type; scanf("%d", &type);
        if (type == 1) {
            int pos, num; char opt[4];
            scanf("%d %d %s", &pos, &num, opt);
            if (g[pos] == 0) totalZero--;
            A[pos] = num; C[pos] = opt[0];
            int v = calcG(pos);
            if (v == 0) totalZero++;
            setG(pos, v);
            int nxt = (pos + 1) % n;
            int oldn = g[nxt];
            int v2 = calcG(nxt);
            if (oldn == 0) totalZero--;
            if (v2 == 0) totalZero++;
            setG(nxt, v2);
        } else {
            int pos; scanf("%d", &pos);
            long long z = totalZero - (g[pos] == 0 ? 1 : 0) + (A[pos] == 0 ? 1 : 0);
            if (z <= 0) { printf("-1\n"); continue; }
            pos_ = pos;
            int lo = 1, hi = n / 2, ans = 0;
            if (hi >= 1) {
                while (lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    if (check(mid)) { ans = mid; lo = mid + 1; }
                    else hi = mid - 1;
                }
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}
