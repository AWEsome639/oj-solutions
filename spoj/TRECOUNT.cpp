#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000000;
const int MAXN = 1427;
const int MAXH = 20;

// dp[n][h]: number of balanced BST shapes with n nodes, root height h (h>=0)
long long dp[MAXN+1][MAXH+1];
long long tot[MAXN+1];

int main() {
    // empty tree: height -1, represented by dp[0] special
    dp[0][0] = 0; // placeholder; n=0 handled separately
    // n=1
    dp[1][0] = 1;
    tot[1] = 1;

    for (int n = 2; n <= MAXN; n++) {
        for (int i = 0; i < n; i++) {
            int j = n - 1 - i;
            // left height options
            vector<int> hlOpts;
            if (i == 0) hlOpts.push_back(-1);
            else for (int h = 0; h <= MAXH; h++) if (dp[i][h]) hlOpts.push_back(h);
            vector<int> hrOpts;
            if (j == 0) hrOpts.push_back(-1);
            else for (int h = 0; h <= MAXH; h++) if (dp[j][h]) hrOpts.push_back(h);

            for (int hl : hlOpts) {
                for (int hr : hrOpts) {
                    if (abs(hl - hr) > 1) continue;
                    int h = 1 + max(hl, hr);
                    long long cl = (i == 0) ? 1 : dp[i][hl];
                    long long cr = (j == 0) ? 1 : dp[j][hr];
                    dp[n][h] = (dp[n][h] + cl * cr) % MOD;
                }
            }
        }
        for (int h = 0; h <= MAXH; h++) tot[n] = (tot[n] + dp[n][h]) % MOD;
    }

    int n;
    while (cin >> n) {
        printf("%09lld\n", tot[n]);
    }
    return 0;
}
