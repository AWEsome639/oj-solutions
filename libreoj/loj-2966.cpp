#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;

int K;
int runs;          /* number of colour blocks */
int colOf[105], amount[105];
int memo[105][105][6];
bool mark[105][105][6];

int dp(int l, int r, int carry) {
    if (l > r) return 0;
    if (mark[l][r][carry]) return memo[l][r][carry];
    int extra = carry < K ? carry : K;
    int best = max(0, K - (amount[l] + extra)) + dp(l + 1, r, 0);
    for (int m = l + 1; m <= r; ++m) {
        if (colOf[m] != colOf[l]) continue;
        int add = amount[l] + extra;
        if (add > K) add = K;
        int cand = dp(l + 1, m - 1, 0) + dp(m, r, add);
        if (cand < best) best = cand;
    }
    mark[l][r][carry] = true;
    return memo[l][r][carry] = best;
}

int main() {
    int n;
    if (scanf("%d %d", &n, &K) != 2) return 0;
    runs = 0;
    for (int i = 0, x; i < n; ++i) {
        scanf("%d", &x);
        if (runs > 0 && colOf[runs - 1] == x) ++amount[runs - 1];
        else { colOf[runs] = x; amount[runs] = 1; ++runs; }
    }
    printf("%d\n", dp(0, runs - 1, 0));
    return 0;
}
