#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXS = 100000 + 10, K = 12;
ll dp[MAXS][K];
int main() {
	int T; scanf("%d", &T);
	while (T--) {
		int n, k, p; scanf("%d%d%d", &n, &k, &p);
		memset(dp, 0, sizeof(dp));
		dp[0][0] = 1;
		int lim = n * k;
		for (int i = 0; i <= lim; ++i) {
			for (int j = 1; j <= min(i, k); ++j) {
				dp[i][j] = (dp[i][j] + dp[i - j][j] + dp[i - j][j - 1]) % p;
				if (i > n) dp[i][j] = (dp[i][j] - dp[i - n - 1][j - 1] + p) % p;
			}
		}
		ll ans = 0;
		for (int j = 0; j <= k; ++j)
			for (int i = 0; i <= lim; ++i) {
				ans = (ans + dp[i][j] * dp[i][k - j]) % p;
				if (j < k) ans = (ans + dp[i][j] * dp[i][k - j - 1]) % p;
			}
		printf("%lld\n", ans);
	}
	return 0;
}
// Time: O(n*k^2), Memory: O(n*k)
