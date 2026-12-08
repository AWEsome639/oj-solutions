// LOJ 2059 「TJOI / HEOI2016」字符串
// 后缀数组 + ST 表 RMQ + 可持久化线段树(按 rank 存位置) + 二分答案
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 100005;
static const int MAXLOG = 18;
int n, m;
char s[MAXN];
int sa[MAXN], rk[MAXN], tmp_[MAXN], cnt_[MAXN];
int hh[MAXN];   // hh[i] = lcp(sa[i], sa[i-1]), hh[0]=0
int st[MAXLOG][MAXN];
int lg2[MAXN];

void buildSA() {
    int N = n, m = 27;
    int *x = rk, *y = tmp_;
    for (int i = 0; i < m; i++) cnt_[i] = 0;
    for (int i = 0; i < N; i++) cnt_[x[i] = s[i] - 'a' + 1]++;
    for (int i = 1; i < m; i++) cnt_[i] += cnt_[i - 1];
    for (int i = N - 1; i >= 0; i--) sa[--cnt_[x[i]]] = i;
    for (int k = 1; k < N; k <<= 1) {
        int p = 0;
        for (int i = N - k; i < N; i++) y[p++] = i;
        for (int i = 0; i < N; i++) if (sa[i] >= k) y[p++] = sa[i] - k;
        for (int i = 0; i < m; i++) cnt_[i] = 0;
        for (int i = 0; i < N; i++) cnt_[x[y[i]]]++;
        for (int i = 1; i < m; i++) cnt_[i] += cnt_[i - 1];
        for (int i = N - 1; i >= 0; i--) sa[--cnt_[x[y[i]]]] = y[i];
        swap(x, y);
        p = 1; x[sa[0]] = 0;
        for (int i = 1; i < N; i++) {
            if (y[sa[i]] != y[sa[i - 1]] ||
                (sa[i] + k < N ? y[sa[i] + k] : -1) != (sa[i - 1] + k < N ? y[sa[i - 1] + k] : -1)) p++;
            x[sa[i]] = p - 1;
        }
        if (p >= N) break;
        m = p;
    }
    if (x != rk) memcpy(rk, x, sizeof(int) * N);
    for (int i = 0; i < N; i++) rk[sa[i]] = i;
}

void buildHeight() {
    int k = 0;
    hh[0] = 0;
    for (int i = 0; i < n; i++) {
        if (rk[i] == 0) { k = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        hh[rk[i]] = k;
        if (k) k--;
    }
}

void buildST() {
    lg2[1] = 0;
    for (int i = 2; i <= n; i++) lg2[i] = lg2[i >> 1] + 1;
    for (int i = 0; i < n; i++) st[0][i] = hh[i];
    for (int k = 1; (1 << k) <= n; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
}

// min of hh[l..r], l<=r ; 返回大数表示空
inline int qmin(int l, int r) {
    if (l > r) return 1 << 30;
    int k = lg2[r - l + 1];
    return min(st[k][l], st[k][r - (1 << k) + 1]);
}

// ---- 可持久化线段树: 版本 i = sa[0..i-1] ----
static const int MAXNODE = 2400000;
int lc[MAXNODE], rc[MAXNODE], cc[MAXNODE];
int nodeCnt = 0;
int root[MAXN];

int insert_(int prev, int l, int r, int pos) {
    int cur = ++nodeCnt;
    lc[cur] = lc[prev]; rc[cur] = rc[prev]; cc[cur] = cc[prev] + 1;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = insert_(lc[prev], l, mid, pos);
    else rc[cur] = insert_(rc[prev], mid + 1, r, pos);
    return cur;
}

int countRange(int a, int b, int l, int r, int ql, int qr) {
    // 版本 a..b 之间(即 version b 减 version a) 落在 [ql,qr] 的个数
    if (ql <= l && r <= qr) return cc[b] - cc[a];
    int mid = (l + r) >> 1, res = 0;
    if (ql <= mid) res += countRange(lc[a], lc[b], l, mid, ql, qr);
    if (qr > mid) res += countRange(rc[a], rc[b], mid + 1, r, ql, qr);
    return res;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (scanf("%s", s) != 1) return 0;
    buildSA();
    buildHeight();
    buildST();
    root[0] = 0;
    for (int i = 0; i < n; i++) root[i + 1] = insert_(root[i], 0, n - 1, sa[i]);
    for (int qi = 0; qi < m; qi++) {
        int a, b, c, d;
        scanf("%d %d %d %d", &a, &b, &c, &d);
        --a; --b; --c; --d;
        int maxL = min(b - a + 1, d - c + 1);
        int rc_ = rk[c];
        int lo_ = 0, hi_ = 0;
        int ans = 0;
        int loB = 1, hiB = maxL;
        while (loB <= hiB) {
            int mid = (loB + hiB) >> 1;
            // 找 rank 区间 [lo, hi] 使 lcp >= mid
            int lo = 0, hi = rc_, L, R;
            // lo: 最小 r 使 qmin(r+1, rc_) >= mid
            int l1 = 0, r1 = rc_;
            while (l1 < r1) {
                int mm = (l1 + r1) >> 1;
                if (qmin(mm + 1, rc_) >= mid) r1 = mm; else l1 = mm + 1;
            }
            L = l1;
            // hi: 最大 r 使 qmin(rc_+1, r) >= mid
            int l2 = rc_, r2 = n - 1;
            while (l2 < r2) {
                int mm = (l2 + r2 + 1) >> 1;
                if (qmin(rc_ + 1, mm) >= mid) l2 = mm; else r2 = mm - 1;
            }
            R = l2;
            // 是否存在位置 p in [a, b-mid+1] 且 rk[p] in [L,R]
            int ql = a, qr = b - mid + 1;
            int cntFound = 0;
            if (ql <= qr) cntFound = countRange(root[L], root[R + 1], 0, n - 1, ql, qr);
            if (cntFound > 0) { ans = mid; loB = mid + 1; }
            else hiB = mid - 1;
        }
        printf("%d\n", ans);
    }
    return 0;
}
