#include <bits/stdc++.h>
using namespace std;
static int n;
static int bit[500005];
static void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}
static int kth(int k) {
    int idx = 0, mask = 1;
    while ((mask << 1) <= n) mask <<= 1;
    for (int d = mask; d; d >>= 1) {
        int nx = idx + d;
        if (nx <= n && bit[nx] < k) { idx = nx; k -= bit[nx]; }
    }
    return idx + 1;
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<int> P(n + 1), pos(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%d", &P[i]);
    for (int i = 1; i <= n; i++) add(i, 1);
    for (int i = n; i >= 1; i--) {
        int p = kth(P[i]);
        pos[p] = i;
        add(p, -1);
    }
    for (int i = 1; i <= n; i++) printf("%d%c", pos[i], i == n ? '\n' : ' ');
    return 0;
}
