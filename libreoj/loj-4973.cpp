#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, p, d;
    scanf("%lld %lld %lld", &n, &p, &d);
    vector<long long> w(n + 1, 0), pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &w[i]);
        pref[i] = pref[i - 1] + w[i];
    }
    // W[j] = sum of w[j..j+d-1], j = 1..n-d+1
    vector<long long> W(n + 2, 0);
    for (int j = 1; j + d - 1 <= n; j++)
        W[j] = pref[j + d - 1] - pref[j - 1];

    deque<int> dq; // indices j, W[j] decreasing
    int ans = 0, l = 1;
    for (int r = 1; r <= n; r++) {
        if (r >= d) {
            int j = r - d + 1;
            while (!dq.empty() && W[dq.back()] <= W[j]) dq.pop_back();
            dq.push_back(j);
        }
        long long best = dq.empty() ? 0 : W[dq.front()];
        while (pref[r] - pref[l - 1] - best > p) {
            l++;
            while (!dq.empty() && dq.front() < l) dq.pop_front();
            best = dq.empty() ? 0 : W[dq.front()];
        }
        ans = max(ans, r - l + 1);
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
