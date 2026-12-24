#include <bits/stdc++.h>
using namespace std;
// ROI 2018 Day 2 Quick Sort: sort permutation with <=15000 ops S(l,r)
// S(l,r): subarray becomes a[l+1],a[l+3],...,a[l],a[l+2],...
// Construction works on inverse permutation using inverse operations, then outputs in reverse order.
static const int MAXN = 3005;
int n;
int invPos[MAXN], a[MAXN], b[MAXN];
vector<pair<int,int>> ops;
static inline void workInv(int l, int r) {
    if (l >= r) return;
    memcpy(b + l, a + l, (r - l + 1) * sizeof(int));
    int p = l;
    for (int i = l + 1; i <= r; i += 2) a[i] = b[p++];
    for (int i = l; i <= r; i += 2) a[i] = b[p++];
    ops.push_back({l, r});
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) { int x; scanf("%d", &x); invPos[x] = i; }
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    const int RAND_OPS = 60;
    const int LIMIT = 15000;
    while (true) {
        memcpy(a, invPos, (n + 1) * sizeof(int));
        ops.clear();
        for (int t = 0; t < RAND_OPS; ++t) {
            int l = (int)(rng() % n) + 1, r = (int)(rng() % n) + 1;
            if (l > r) swap(l, r);
            if (l < r) workInv(l, r);
        }
        for (int i = n; i >= 1; --i) {
            if (a[i] != i) {
                int p = i;
                while (a[p] != i) --p;
                while ((p << 1) <= i) { p <<= 1; workInv(1, p); }
                if (p != i) workInv(2 * p - i + 1, i);
            }
        }
        if ((int)ops.size() <= LIMIT) break;
    }
    printf("%d\n", (int)ops.size());
    for (int i = (int)ops.size() - 1; i >= 0; --i) printf("%d %d\n", ops[i].first, ops[i].second);
    return 0;
}
