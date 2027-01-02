// MOZPWS - Playing With Subarray
// B[i] = min(A[i..i+K-1]) (length-K sliding window minimum).
// Query [L,R]: valid start i in [L, R-K+1]; answer = max(B[i] over that range).
// If the interval length is smaller than K, answer is Impossible.
#include <cstdio>
#include <vector>
#include <deque>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    for (int cas = 1; cas <= t; ++cas) {
        int n, K;
        scanf("%d %d", &n, &K);
        vector<long long> A(n + 1);
        for (int i = 1; i <= n; ++i) scanf("%lld", &A[i]);

        int m = n - K + 1;
        vector<long long> B(m + 1);
        deque<int> dq; // indices, A value increasing
        for (int i = 1; i <= n; ++i) {
            while (!dq.empty() && A[dq.back()] >= A[i]) dq.pop_back();
            dq.push_back(i);
            if (dq.front() <= i - K) dq.pop_front();
            if (i >= K) B[i - K + 1] = A[dq.front()];
        }

        // Sparse table for range maximum of B[1..m].
        int LOG = 1;
        while ((1 << LOG) <= m) ++LOG;
        vector<vector<long long>> st(LOG, vector<long long>(m + 1));
        for (int i = 1; i <= m; ++i) st[0][i] = B[i];
        for (int j = 1; j < LOG; ++j) {
            for (int i = 1; i + (1 << j) - 1 <= m; ++i) {
                st[j][i] = max(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
            }
        }
        vector<int> lg(m + 1, 0);
        for (int i = 2; i <= m; ++i) lg[i] = lg[i / 2] + 1;

        auto rangeMax = [&](int l, int r) -> long long {
            int k = lg[r - l + 1];
            return max(st[k][l], st[k][r - (1 << k) + 1]);
        };

        int Q;
        scanf("%d", &Q);
        printf("Case %d:\n", cas);
        while (Q--) {
            int L, R;
            scanf("%d %d", &L, &R);
            if (R - L + 1 < K) {
                printf("Impossible\n");
            } else {
                int hi = R - K + 1;
                printf("%lld\n", rangeMax(L, hi));
            }
        }
    }
    return 0;
}
