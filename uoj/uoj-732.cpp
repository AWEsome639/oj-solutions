// UOJ #732 【JOISC2022】Fish 2
// Baseline (5 pts, Subtask 1 only): per query, per fish, greedy expansion clipped to [L,R].
// Rigor: greediness is confluent (eating ANY affordable neighbour never hurts: sum only grows),
// so the maximal reachable interval from i is unique -> the clipped simulation is exact.
// Cost per query O(len^2); every other subtask needs O((N+Q) log^2), see uoj-732.md.
#include <bits/stdc++.h>
using namespace std;
int n, q;
static vector<long long> a;

static int rd() {
    int x;
    if (scanf("%d", &x) != 1) abort();
    return x;
}

int main() {
    n = rd();
    a.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) {
        long long v;
        if (scanf("%lld", &v) != 1) abort();
        a[i] = v;
    }
    q = rd();
    while (q--) {
        int t = rd();
        if (t == 1) {
            int x = rd();
            long long y;
            if (scanf("%lld", &y) != 1) abort();
            a[x] = y;
        } else {
            int L = rd(), R = rd();
            int ans = 0;
            for (int i = L; i <= R; i++) {
                int l = i, r = i;
                long long s = a[i];
                while (l > L || r < R) {
                    if (l > L && a[l - 1] <= s) { --l; s += a[l]; }
                    else if (r < R && a[r + 1] <= s) { ++r; s += a[r]; }
                    else break;
                }
                if (l == L && r == R) ++ans;
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}
