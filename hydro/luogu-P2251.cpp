#include <bits/stdc++.h>
using namespace std;

// Sliding window minimum with a monotonic deque of indices.
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);

    deque<int> dq;  // indices, values kept increasing from front to back
    for (int i = 0; i < n; ++i) {
        // Pop larger elements from the back: they can never be the minimum again.
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        // Drop the index that fell out of the window [i-m+1, i].
        if (dq.front() <= i - m) dq.pop_front();
        if (i >= m - 1) printf("%d\n", a[dq.front()]);
    }
    return 0;
}
