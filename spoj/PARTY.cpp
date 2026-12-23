#include <bits/stdc++.h>
using namespace std;

int main() {
    int budget, n;
    while (scanf("%d %d", &budget, &n) == 2) {
        if (budget == 0 && n == 0) break;

        vector<int> fee(n), fun(n);
        for (int i = 0; i < n; i++) {
            scanf("%d %d", &fee[i], &fun[i]);
        }

        // dp[c] = maximum fun using total entrance fee exactly c
        const int NEG = -1000000000;
        vector<int> dp(budget + 1, NEG);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            for (int c = budget; c >= fee[i]; c--) {
                if (dp[c - fee[i]] != NEG) {
                    int cand = dp[c - fee[i]] + fun[i];
                    if (cand > dp[c]) dp[c] = cand;
                }
            }
        }

        // pick the highest fun; on a tie, the smallest total fee
        int bestFun = -1, bestCost = 0;
        for (int c = 0; c <= budget; c++) {
            if (dp[c] == NEG) continue;
            if (dp[c] > bestFun || (dp[c] == bestFun && c < bestCost)) {
                bestFun = dp[c];
                bestCost = c;
            }
        }

        printf("%d %d\n", bestCost, bestFun);
    }
    return 0;
}
