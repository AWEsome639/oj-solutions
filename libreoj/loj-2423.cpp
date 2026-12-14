#include <bits/stdc++.h>
using namespace std;

/* Binary search the answer: can we make every jump at least d?
   Greedy from the start, remove any stone too close to the previous kept
   position. */

int L, N, M;
vector<int> d;

bool ok(int x) {
    int removed = 0, last = 0;
    for (int i = 1; i <= N; ++i) {
        if (d[i] - last < x) ++removed;
        else last = d[i];
    }
    if (L - last < x) ++removed;
    return removed <= M;
}

int main() {
    if (scanf("%d %d %d", &L, &N, &M) != 1 + 1 + 1) return 0;
    d.assign(N + 2, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &d[i]);
    int lo = 1, hi = L, ans = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (ok(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
