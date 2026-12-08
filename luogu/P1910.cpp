// P1910 L 国的战斗之间谍：二维 0/1 背包（伪装度 ≤ M，工资 ≤ X，最大化资料）
#include <cstdio>
#include <algorithm>
using namespace std;
static int dp[1005][1005];
int main() {
    int n, M, X;
    if (scanf("%d %d %d", &n, &M, &X) != 3) return 0;
    for (int k = 0; k < n; ++k) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        for (int i = M; i >= b; --i)
            for (int j = X; j >= c; --j)
                dp[i][j] = max(dp[i][j], dp[i - b][j - c] + a);
    }
    printf("%d\n", dp[M][X]);
    return 0;
}
