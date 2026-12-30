// bzoj-P1636 [Usaco2007 Jan] Balanced Lineup
// Range RMQ: for each query [l,r] output max height - min height.
// Sparse table, O(N log N) preprocess, O(1) per query.
#include <cstdio>
#include <algorithm>
using namespace std;

const int MAXN = 50005;
const int K = 17;

int mx[K][MAXN], mn[K][MAXN], lg[MAXN];

int main() {
    int N, Q;
    scanf("%d %d", &N, &Q);
    for (int i = 1; i <= N; ++i) {
        scanf("%d", &mx[0][i]);
        mn[0][i] = mx[0][i];
    }

    lg[1] = 0;
    for (int i = 2; i <= N; ++i) lg[i] = lg[i / 2] + 1;

    for (int k = 1; (1 << k) <= N; ++k) {
        for (int i = 1; i + (1 << k) - 1 <= N; ++i) {
            mx[k][i] = max(mx[k - 1][i], mx[k - 1][i + (1 << (k - 1))]);
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][i + (1 << (k - 1))]);
        }
    }

    while (Q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        int k = lg[r - l + 1];
        int hi = max(mx[k][l], mx[k][r - (1 << k) + 1]);
        int lo = min(mn[k][l], mn[k][r - (1 << k) + 1]);
        printf("%d\n", hi - lo);
    }
    return 0;
}
