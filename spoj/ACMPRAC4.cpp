#include <bits/stdc++.h>
using namespace std;

// Greedy check: can we partition P into at most M groups with max sum <= limit?
bool check(const vector<int>& P, int M, int limit) {
    int cnt = 1, sum = 0;
    for (int x : P) {
        if (sum + x > limit) {
            ++cnt;
            sum = x;
        } else {
            sum += x;
        }
    }
    return cnt <= M;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<int> P(N);
        int maxP = 0, sumP = 0;
        for (int i = 0; i < N; ++i) {
            cin >> P[i];
            maxP = max(maxP, P[i]);
            sumP += P[i];
        }
        int lo = maxP, hi = sumP, ans = sumP;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (check(P, M, mid)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
