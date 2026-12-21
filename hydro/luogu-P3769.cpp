#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;

int n;
int B[MAXN], C[MAXN], Dv[MAXN];
int dp[MAXN];

struct Point {
    int a, b, c, d;
};

Point p[MAXN];

struct Item {
    int b, c, d, tag, id;
};

Item arr[MAXN];
Item buf[MAXN];

int bit[MAXN];
int dn;

bool cmpPoint(const Point &u, const Point &v) {
    if (u.a != v.a) return u.a < v.a;
    if (u.b != v.b) return u.b < v.b;
    if (u.c != v.c) return u.c < v.c;
    return u.d < v.d;
}

bool cmpItem(const Item &u, const Item &v) {
    if (u.b != v.b) return u.b < v.b;
    if (u.tag != v.tag) return u.tag < v.tag;
    return u.c < v.c;
}

static inline void bitUpdate(int pos, int val) {
    for (int x = pos; x <= dn; x += (x & (-x))) {
        if (bit[x] < val) bit[x] = val;
    }
}

static inline int bitQuery(int pos) {
    int res = 0;
    for (int x = pos; x > 0; x -= (x & (-x))) {
        if (bit[x] > res) res = bit[x];
    }
    return res;
}

static inline void bitClear(int pos) {
    for (int x = pos; x <= dn; x += (x & (-x))) bit[x] = 0;
}

/* inner cdq: segment already ordered by b, split by position,
   merge by c with a max bit over d; only tag 0 may be a source */
void innerCDQ(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    innerCDQ(l, mid);
    innerCDQ(mid + 1, r);

    int i = l;
    for (int j = mid + 1; j <= r; ++j) {
        while (i <= mid && arr[i].c <= arr[j].c) {
            if (arr[i].tag == 0) bitUpdate(arr[i].d, dp[arr[i].id]);
            ++i;
        }
        if (arr[j].tag == 1) {
            int v = bitQuery(arr[j].d);
            if (v > 0 && v + 1 > dp[arr[j].id]) dp[arr[j].id] = v + 1;
        }
    }
    for (int t = l; t < i; ++t) {
        if (arr[t].tag == 0) bitClear(arr[t].d);
    }

    int x = l, y = mid + 1, k = l;
    while (x <= mid && y <= r) {
        if (arr[x].c <= arr[y].c) buf[k++] = arr[x++];
        else buf[k++] = arr[y++];
    }
    while (x <= mid) buf[k++] = arr[x++];
    while (y <= r) buf[k++] = arr[y++];
    for (int t = l; t <= r; ++t) arr[t] = buf[t];
}

/* outer cdq: index order equals lexicographic order of (a,b,c,d) */
void solveCDQ(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    solveCDQ(l, mid);

    int k = 0;
    for (int i = l; i <= mid; ++i) {
        arr[k].b = B[i];
        arr[k].c = C[i];
        arr[k].d = Dv[i];
        arr[k].tag = 0;
        arr[k].id = i;
        ++k;
    }
    for (int i = mid + 1; i <= r; ++i) {
        arr[k].b = B[i];
        arr[k].c = C[i];
        arr[k].d = Dv[i];
        arr[k].tag = 1;
        arr[k].id = i;
        ++k;
    }
    sort(arr, arr + k, cmpItem);
    innerCDQ(0, k - 1);

    solveCDQ(mid + 1, r);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d %d %d %d", &p[i].a, &p[i].b, &p[i].c, &p[i].d);
    }

    sort(p, p + n, cmpPoint);

    for (int i = 0; i < n; ++i) {
        B[i] = p[i].b;
        C[i] = p[i].c;
        Dv[i] = p[i].d;
        dp[i] = 1;
    }

    vector<int> vals(Dv, Dv + n);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    dn = (int)vals.size();
    for (int i = 0; i < n; ++i) {
        Dv[i] = (int)(lower_bound(vals.begin(), vals.end(), Dv[i]) - vals.begin()) + 1;
    }

    if (n > 0) solveCDQ(0, n - 1);

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (dp[i] > ans) ans = dp[i];
    }
    printf("%d\n", ans);
    return 0;
}
