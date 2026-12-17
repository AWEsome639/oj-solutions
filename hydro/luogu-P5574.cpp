#include <bits/stdc++.h>
using namespace std;

static const long long INF = (long long)1e18;
static const int MAXN = 25005;

int n, K;
int a[MAXN];
long long prevdp[MAXN], curdp[MAXN];

int bit[MAXN];
int curL = 1, curR = 0;
int curSize = 0;
long long curCost = 0;

inline void bitAdd(int x, int v) {
    for (; x <= n; x += x & -x) bit[x] += v;
}

inline int bitSum(int x) {
    int s = 0;
    for (; x > 0; x -= x & -x) s += bit[x];
    return s;
}

inline void addRight(int pos) {
    int x = a[pos];
    curCost += bitSum(x - 1);
    bitAdd(x, 1);
    ++curSize;
}

inline void addLeft(int pos) {
    int x = a[pos];
    curCost += (long long)curSize - bitSum(x);
    bitAdd(x, 1);
    ++curSize;
}

inline void removeRight(int pos) {
    int x = a[pos];
    curCost -= bitSum(x - 1);
    bitAdd(x, -1);
    --curSize;
}

inline void removeLeft(int pos) {
    int x = a[pos];
    curCost -= (long long)curSize - bitSum(x);
    bitAdd(x, -1);
    --curSize;
}

inline void moveTo(int l, int r) {
    while (curL > l) addLeft(--curL);
    while (curR < r) addRight(++curR);
    while (curL < l) removeLeft(curL++);
    while (curR > r) removeRight(curR--);
}

void solve(int l, int r, int optl, int optr) {
    if (l > r) return;

    int mid = (l + r) >> 1;
    int upper = min(optr, mid - 1);
    int bestk = -1;
    long long best = INF;

    for (int t = optl; t <= upper; ++t) {
        if (prevdp[t] >= INF) continue;
        moveTo(t + 1, mid);
        long long val = prevdp[t] + curCost;
        if (val < best) {
            best = val;
            bestk = t;
        }
    }

    curdp[mid] = best;
    solve(l, mid - 1, optl, bestk);
    solve(mid + 1, r, bestk, optr);
}

int main() {
    scanf("%d %d", &n, &K);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    int kk = min(K, n);

    for (int i = 0; i <= n; ++i) prevdp[i] = INF;
    prevdp[0] = 0;

    for (int j = 1; j <= kk; ++j) {
        for (int i = 0; i <= n; ++i) curdp[i] = INF;
        solve(j, n, j - 1, n - 1);
        swap(prevdp, curdp);
    }

    printf("%lld\n", prevdp[n]);
    return 0;
}
