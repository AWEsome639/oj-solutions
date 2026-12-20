#include <bits/stdc++.h>
using namespace std;

static const long long BIGC = 1000000000LL;
static const long long INFLL = (1LL << 62);

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> b(n + 2);
    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        b[i] = x - i;
    }
    b[0] = -BIGC;
    b[n + 1] = BIGC;

    // d[i] = length of the longest nondecreasing subsequence ending at i.
    vector<int> d(n + 2, 0);
    vector<long long> tails;
    tails.reserve(n);

    for (int i = 1; i <= n; ++i) {
        int p = int(upper_bound(tails.begin(), tails.end(), b[i]) - tails.begin());
        d[i] = p + 1;
        if (p == int(tails.size())) {
            tails.push_back(b[i]);
        } else {
            tails[p] = b[i];
        }
    }

    int bestLen = int(tails.size());
    d[n + 1] = bestLen + 1;

    // dp[i] = minimum cost when i is kept and the kept prefix has maximum length.
    vector<long long> dp(n + 2, INFLL);
    vector<vector<int>> byLen(bestLen + 2);

    dp[0] = 0;
    byLen[0].push_back(0);

    for (int i = 1; i <= n + 1; ++i) {
        int need = (i == n + 1 ? bestLen : d[i] - 1);

        for (int j : byLen[need]) {
            if (b[j] > b[i]) continue;

            // Cost of changing positions j+1 ... i-1.
            // An optimal assignment is a prefix set to b[j] and a suffix set to b[i].
            long long right = 0;
            for (int t = j + 1; t < i; ++t) {
                right += llabs(b[t] - b[i]);
            }

            long long best = right;
            long long left = 0;

            for (int t = j + 1; t < i; ++t) {
                right -= llabs(b[t] - b[i]);
                left += llabs(b[t] - b[j]);

                long long cur = left + right;
                if (cur < best) best = cur;
            }

            long long cand = dp[j] + best;
            if (cand < dp[i]) dp[i] = cand;
        }

        if (i <= n) {
            byLen[d[i]].push_back(i);
        }
    }

    cout << n - bestLen << '\n';
    cout << dp[n + 1] << '\n';

    return 0;
}
