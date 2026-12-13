#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    vector<long long> diffA(n + 2, 0), diffB(n + 2, 0);
    auto addRange = [&](int l, int r, long long slope, long long inter) {
        if (l > r) return;
        diffA[l] += slope; diffA[r + 1] -= slope;
        diffB[l] += inter; diffB[r + 1] -= inter;
    };

    map<long long, int> prev;
    for (int i = 1; i <= n; i++) {
        auto it = prev.find(a[i]);
        if (it == prev.end()) { prev[a[i]] = i; continue; }
        int p = it->second;
        prev[a[i]] = i;
        int g = i - p;
        int swR = n - p + 1;
        // Region 1: d in [g+1, min(i, swR)], C = d - g
        int r1 = min(i, swR);
        addRange(g + 1, r1, 1, -g);
        // Region 2: d in [i+1, swR], C = p
        addRange(i + 1, swR, 0, p);
        // Region 3: d in [swR+1, i], C = n-i+1
        addRange(swR + 1, i, 0, n - i + 1);
        // Region 4: d in [max(i, swR)+1, n], C = n-d+1
        addRange(max(i, swR) + 1, n, -1, n + 1);
    }

    long long A = 0, B = 0;
    for (int d = 1; d <= n; d++) {
        A += diffA[d];
        B += diffB[d];
        long long dup = A * d + B;
        long long s = (long long)d * (n - d + 1) - dup;
        printf("%lld%c", s, d == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
