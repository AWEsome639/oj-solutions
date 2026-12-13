#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
int main() {
	int T; scanf("%d", &T);
	while (T--) {
		int n; scanf("%d", &n);
		vector<int> h(n), pos(n);
		int odd = 0, even = 0;
		for (int j = 0; j < n; ++j) {
			scanf("%d", &h[j]);
			if (h[j] & 1) { ++odd; pos[j] = odd; }
			else { ++even; pos[j] = even; }
		}
		vector<int> afterOdd(odd + 1, 0), afterEven(even + 1, 0);
		for (int j = 0; j < n; ++j)
			for (int k = j + 1; k < n; ++k)
				if ((h[j] & 1) != (h[k] & 1) && abs(h[j] - h[k]) >= 2) {
					if (h[k] & 1) afterOdd[pos[k]] = max(afterOdd[pos[k]], pos[j]);
					else afterEven[pos[k]] = max(afterEven[pos[k]], pos[j]);
				}
		vector<vector<long long>> dp(odd + 1, vector<long long>(even + 1, 0));
		dp[0][0] = 1;
		for (int j = 0; j <= odd; ++j)
			for (int k = 0; k <= even; ++k) {
				if (j > 0 && afterOdd[j] <= k) dp[j][k] = (dp[j][k] + dp[j - 1][k]) % MOD;
				if (k > 0 && afterEven[k] <= j) dp[j][k] = (dp[j][k] + dp[j][k - 1]) % MOD;
			}
		printf("%lld\n", dp[odd][even]);
	}
	return 0;
}
// Time: O(N^2), Memory: O(N^2)
