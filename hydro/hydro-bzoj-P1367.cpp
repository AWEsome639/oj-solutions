#include <bits/stdc++.h>
// bzoj-P1367 [Baltic2004] sequence
//
// Given t[1..n], find a strictly increasing integer sequence z[1..n]
// minimizing R = sum |z_i - t_i|.
//
// Put b_i = z_i - i.  Then z strictly increasing <=> b non-decreasing,
// and sum |z_i - t_i| = sum |b_i - (t_i - i)|.
// For a non-decreasing b the minimum of sum |b_i - a_i| is obtained by the
// classic slope-trick heap: keep a max-heap of breakpoints; for each a push
// it, and if the maximum exceeds a, pay (max - a), drop the maximum and push
// a again.  Every step adds one element, so O(n log n) time and O(n) memory.
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::priority_queue<long long> pq;
    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        long long t;
        if (scanf("%lld", &t) != 1) break;
        long long a = t - (long long)i;
        pq.push(a);
        if (pq.top() > a) {
            ans += pq.top() - a;
            pq.pop();
            pq.push(a);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
