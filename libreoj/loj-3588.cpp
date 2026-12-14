#include <bits/stdc++.h>
using namespace std;

static int N, M, K, X;
static int H[10005], D[10005], Have[10005];
static int fa[10005], Cnt[10005];
static long long heapv[10005];
static int heapn = 0;

static int getfather(int x) {
    int r = x;
    while (fa[r] != r) r = fa[r];
    while (fa[x] != x) { int nx = fa[x]; fa[x] = r; x = nx; }
    return r;
}
static inline int earliest(int i, int c) {
    if (D[i] == 0) return (H[i] - c * X < X) ? M + 1 : 1;
    long long num = 1LL * (c + 1) * X - H[i] - 1;
    long long day = num / D[i] + 1;
    if (day < 1) day = 1;
    if (day > M + 1) day = M + 1;
    return (int)day;
}
static inline void heapPush(long long v) {
    int i = ++heapn;
    while (i > 1) {
        int p = i >> 1;
        if (heapv[p] >= v) break;
        heapv[i] = heapv[p]; i = p;
    }
    heapv[i] = v;
}
static inline long long heapPop() {
    long long ret = heapv[1];
    long long v = heapv[heapn--];
    int i = 1;
    while (true) {
        int l = i << 1;
        if (l > heapn) break;
        int r = l | 1;
        int c = (r <= heapn && heapv[r] > heapv[l]) ? r : l;
        if (heapv[c] <= v) break;
        heapv[i] = heapv[c]; i = c;
    }
    heapv[i] = v;
    return ret;
}

int main() {
    if (scanf("%d %d %d %d", &N, &M, &K, &X) != 4) return 0;
    for (int i = 1; i <= N; i++) { scanf("%d %d", &H[i], &D[i]); Have[i] = 0; }
    for (int d = 1; d <= M + 1; d++) { fa[d] = d; Cnt[d] = (d <= M ? K : 0); }
    for (int i = 1; i <= N; i++) heapPush(((1LL * H[i] + 1LL * M * D[i]) << 20) | i);
    while (heapn > 0) {
        long long key = heapPop();
        int id = (int)(key & ((1 << 20) - 1));
        long long cur = key >> 20;
        int h = Have[id];
        while (true) {
            int day = getfather(earliest(id, h));
            if (day > M) { printf("%lld\n", cur); return 0; }
            Cnt[day]--;
            if (Cnt[day] == 0) fa[day] = getfather(day + 1);
            h++; cur -= X;
            long long top = (heapn > 0) ? (heapv[1] >> 20) : -1;
            if (cur < top) break;
        }
        Have[id] = h;
        heapPush((cur << 20) | id);
    }
    return 0;
}
