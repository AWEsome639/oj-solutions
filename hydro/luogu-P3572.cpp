#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> d(n + 1);
    for (int i = 1; i <= n; ++i) cin >> d[i];

    int q;
    cin >> q;

    vector<int> dp(n + 1);
    vector<int> dq(n + 1);

    while (q--) {
        int k;
        cin >> k;

        int head = 0, tail = 0;
        dp[1] = 0;
        dq[tail++] = 1;

        for (int i = 2; i <= n; ++i) {
            while (head < tail && dq[head] < i - k) {
                ++head;
            }

            int best = dq[head];
            dp[i] = dp[best] + (d[best] <= d[i] ? 1 : 0);

            while (head < tail) {
                int back = dq[tail - 1];
                if (dp[back] > dp[i] ||
                    (dp[back] == dp[i] && d[back] <= d[i])) {
                    --tail;
                } else {
                    break;
                }
            }

            dq[tail++] = i;
        }

        cout << dp[n] << '\n';
    }

    return 0;
}
