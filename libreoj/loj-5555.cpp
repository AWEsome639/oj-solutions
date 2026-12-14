#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<long long> P;

int main() {
    scanf("%d", &n);
    P.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long x; scanf("%lld", &x);
        P[i] = P[i - 1] + x;
    }
    scanf("%d", &q);
    while (q--) {
        int L, R;
        scanf("%d %d", &L, &R);

        vector<int> jstar(n + 1, -1), rstar(n + 1, -1);
        vector<long long> lmin(n + 1, 0), rmax(n + 1, 0);

        // Lmin[r] = min P[j], j in [r-R, r-L]
        deque<int> dq;
        for (int r = 1; r <= n; r++) {
            int j = r - L;
            if (j >= 0) {
                while (!dq.empty() && P[dq.back()] >= P[j]) dq.pop_back();
                dq.push_back(j);
            }
            while (!dq.empty() && dq.front() < r - R) dq.pop_front();
            if (!dq.empty()) {
                jstar[r] = dq.front();
                lmin[r] = P[jstar[r]];
            }
        }

        // Rmax[j] = max P[r], r in [j+L, j+R]
        dq.clear();
        for (int j = 0; j < n; j++) {
            int r = j + L;
            if (r <= n) {
                while (!dq.empty() && P[dq.back()] <= P[r]) dq.pop_back();
                dq.push_back(r);
            }
            while (!dq.empty() && dq.front() > j + R) dq.pop_front();
            if (!dq.empty()) {
                rstar[j] = dq.front();
                rmax[j] = P[rstar[j]];
            }
        }

        // B: active left endpoints j: j < i <= rstar[j]
        vector<long long> B(n + 1, LLONG_MIN);
        priority_queue<pair<long long, int>> hb;
        for (int i = 1; i <= n; i++) {
            int j = i - 1;
            if (rstar[j] != -1) hb.push({rmax[j] - P[j], j});
            while (!hb.empty()) {
                int jj = hb.top().second;
                if (jj >= i || rstar[jj] < i) hb.pop();
                else break;
            }
            if (!hb.empty()) B[i] = hb.top().first;
        }

        // A: active right endpoints r: jstar[r] < i <= r
        vector<long long> A(n + 1, LLONG_MIN);
        priority_queue<pair<long long, int>> ha;
        for (int i = n; i >= 1; i--) {
            int r = i;
            if (jstar[r] != -1) ha.push({P[r] - lmin[r], r});
            while (!ha.empty()) {
                int rr = ha.top().second;
                if (rr < i || jstar[rr] >= i) ha.pop();
                else break;
            }
            if (!ha.empty()) A[i] = ha.top().first;
        }

        unsigned long long ans = 0;
        for (int i = 1; i <= n; i++) {
            long long k = max(A[i], B[i]);
            unsigned long long prod = (unsigned long long)i * (unsigned long long)k;
            ans ^= prod;
        }
        printf("%llu\n", ans);
    }
    return 0;
}
// Time: O(q n log n), Memory: O(n)
