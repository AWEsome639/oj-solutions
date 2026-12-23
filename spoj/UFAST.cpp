#include <bits/stdc++.h>
using namespace std;

bool canUnite(const vector<int>& x, int D, int t) {
    int n = (int)x.size();
    long long cur = (long long)x[0] + t;

    for (int i = 1; i < n; ++i) {
        cur = min((long long)x[i] + t, cur + D);
        if (cur < (long long)x[i] - t) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int N, D;
        cin >> N >> D;

        vector<int> x(N);
        for (int i = 0; i < N; ++i) cin >> x[i];
        sort(x.begin(), x.end());

        // Independent movement: minimize the maximum distance moved.
        int lo = 0, hi = 1000;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (canUnite(x, D, mid)) hi = mid;
            else lo = mid + 1;
        }
        int independent = lo;

        // Sequential movement: minimize the sum of distances moved.
        int L = x.front();
        int R = x.back();
        int M = R - L + 1;
        const int INF = 1000000000;

        vector<int> dp(M, INF), ndp(M, INF);

        for (int p = L; p <= R; ++p) {
            dp[p - L] = abs(x[0] - p);
        }

        for (int i = 1; i < N; ++i) {
            deque<int> dq;
            fill(ndp.begin(), ndp.end(), INF);

            for (int p = L; p <= R; ++p) {
                int idx = p - L;

                while (!dq.empty() && dq.front() < idx - D) {
                    dq.pop_front();
                }

                while (!dq.empty() && dp[dq.back()] >= dp[idx]) {
                    dq.pop_back();
                }

                dq.push_back(idx);
                ndp[idx] = dp[dq.front()] + abs(x[i] - p);
            }

            dp.swap(ndp);
        }

        int sequential = *min_element(dp.begin(), dp.end());
        cout << independent << ' ' << sequential << '\n';
    }

    return 0;
}
