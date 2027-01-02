#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> d;
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        int t = ((b - a) % n + n) % n;
        bool dup = false;
        for (int x : d) if (x == t) dup = true;
        if (!dup) d.push_back(t);
    }
    vector<char> used(n, 0);
    for (int x : d) used[x] = 1;
    for (int off = 0; off < n && (int)d.size() < m; off++) {
        if (!used[off]) { used[off] = 1; d.push_back(off); }
    }
    printf("%lld\n", (long long)n * m);
    for (int off : d) {
        for (int r = 1; r <= n; r++) {
            int c = (r - 1 + off) % n + 1;
            printf("%d %d\n", r, c);
        }
    }
    return 0;
}
