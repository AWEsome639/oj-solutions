#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, s;
    scanf("%d %d", &n, &s);
    vector<vector<int>> c(n);
    vector<int> k(n);
    int totalK = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &k[i]);
        totalK += k[i];
        c[i].resize(k[i]);
        for (int j = 0; j < k[i]; j++) scanf("%d", &c[i][j]);
    }

    // dp[i][j]: after first i groups, total score j achievable
    vector<vector<char>> dp(n + 1, vector<char>(s + 1, 0));
    vector<vector<int>> choice(n + 1, vector<int>(s + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= n; i++) {
        // subset sums of this group
        vector<char> reach(s + 1, 0);
        reach[0] = 1;
        for (int j = 0; j < k[i - 1]; j++) {
            int v = c[i - 1][j];
            for (int x = s; x >= v; x--) {
                if (reach[x - v]) reach[x] = 1;
            }
        }
        vector<int> rb;
        for (int x = 1; x <= s; x++) if (reach[x]) rb.push_back(x);

        for (int j = 0; j <= s; j++) {
            if (!dp[i - 1][j]) continue;
            for (int b : rb) {
                if (j + b > s) break;
                if (!dp[i][j + b]) {
                    dp[i][j + b] = 1;
                    choice[i][j + b] = b;
                }
            }
        }
    }

    if (!dp[n][s]) { printf("No\n"); return 0; }
    printf("Yes\n");

    vector<int> target(n + 1);
    target[n] = s;
    for (int i = n; i >= 1; i--) {
        int b = choice[i][target[i]];
        target[i - 1] = target[i] - b;
    }

    for (int i = 0; i < n; i++) {
        int want = choice[i + 1][target[i + 1]];
        // recover subset summing to want
        vector<char> reach(s + 1, 0);
        vector<vector<int>> par(k[i], vector<int>(s + 1, -1));
        reach[0] = 1;
        for (int j = 0; j < k[i]; j++) {
            int v = c[i][j];
            for (int x = s; x >= v; x--) {
                if (reach[x - v] && !reach[x]) {
                    reach[x] = 1;
                    par[j][x] = x - v;
                }
            }
        }
        vector<int> picks;
        int cur = want;
        for (int j = k[i] - 1; j >= 0; j--) {
            if (par[j][cur] != -1) {
                picks.push_back(j + 1);
                cur = par[j][cur];
            }
        }
        printf("%d\n", (int)picks.size());
        for (int p : picks) printf("%d\n", p);
    }
    return 0;
}
// Time: O(totalK * s), Memory: O(n * s)
