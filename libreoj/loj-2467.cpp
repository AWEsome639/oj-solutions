#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, p, q;
    scanf("%d %d %d", &k, &p, &q);
    vector<long long> c(k + 1);
    long long n = 0;
    for (int i = 1; i <= k; ++i) { scanf("%lld", &c[i]); n += c[i]; }

    // feasibility: max count bound
    for (int i = 1; i <= k; ++i) {
        long long lim = (n + 1) / 2;
        if (i == p && i == q) lim = n / 2 + (n % 2);
        if (c[i] > lim) { printf("0\n"); return 0; }
    }

    priority_queue<pair<long long, int>> pq;
    for (int i = 1; i <= k; ++i) if (c[i] > 0) pq.push({c[i], i});

    vector<int> ans;
    int prev = -1;
    // force first = p
    if (c[p] <= 0) { printf("0\n"); return 0; }
    ans.push_back(p); c[p]--; prev = p;
    // rebuild heap
    while (!pq.empty()) pq.pop();
    for (int i = 1; i <= k; ++i) if (c[i] > 0) pq.push({c[i], i});

    while (!pq.empty()) {
        auto x = pq.top(); pq.pop();
        if (x.second == prev) {
            if (pq.empty()) { printf("0\n"); return 0; }
            auto y = pq.top(); pq.pop();
            ans.push_back(y.second);
            if (--y.first > 0) pq.push(y);
            pq.push(x);
            prev = y.second;
        } else {
            ans.push_back(x.second);
            if (--x.first > 0) pq.push(x);
            prev = x.second;
        }
    }

    if ((long long)ans.size() != n || ans.back() != q) { printf("0\n"); return 0; }
    for (int i = 0; i < n; ++i) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
// Time: O(n log k), Memory: O(n+k)
