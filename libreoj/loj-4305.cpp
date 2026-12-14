#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    int f;
    scanf("%d", &f);
    vector<int> d(n + 1);
    if (f == 1) {
        for (int i = 1; i <= n; ++i) scanf("%d", &d[i]);
    } else {
        int m;
        long long x, y, z;
        scanf("%d %lld %lld %lld", &m, &x, &y, &z);
        for (int i = 1; i <= m; ++i) scanf("%d", &d[i]);
        for (int i = m + 1; i <= n; ++i) {
            long long v = (x * d[i - 2] + y * d[i - 1] + z) % 1000000000LL;
            d[i] = (int)v + 1;
        }
    }

    deque<int> q;
    auto E = [&](int j) -> long long {
        return d[((j - 1) % n) + 1] - (long long)j;
    };
    long long best = LLONG_MAX;
    int bestStart = 1;
    for (int j = 1; j <= 2 * n; ++j) {
        while (!q.empty() && E(q.back()) <= E(j)) q.pop_back();
        q.push_back(j);
        while (q.front() <= j - n) q.pop_front();
        if (j >= n) {
            int s = j - n + 1;
            long long a = s + E(q.front());
            if (a < best) { best = a; bestStart = s; }
        }
    }
    printf("%lld %d\n", best, bestStart);
    return 0;
}
// Time: O(n), Memory: O(n)
