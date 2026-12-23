#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<int> a(N);
        int total = 0;
        bool hasZero = false;

        for (int i = 0; i < N; ++i) {
            cin >> a[i];
            total += a[i];
            if (a[i] == 0) hasZero = true;
        }

        bitset<100001> dp;
        dp.reset();
        dp[0] = 1;  // Empty subset

        for (int x : a) {
            dp |= (dp << x);
        }

        long long answer = 0;

        // If there is no zero, sum 0 can only come from the empty subset.
        int start = hasZero ? 0 : 1;

        for (int s = start; s <= total; ++s) {
            if (dp[s]) {
                answer += s;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
