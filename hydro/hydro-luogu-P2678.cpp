#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, N, M;
    if (scanf("%d %d %d", &L, &N, &M) != 3) return 0;

    // Rock positions, with the finish line stored at index N.
    vector<int> d(N + 1);
    for (int i = 0; i < N; ++i) scanf("%d", &d[i]);
    d[N] = L;

    // Binary search the largest feasible minimum jump distance.
    int lo = 1, hi = L, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int last = 0;      // position of the last rock we keep
        int removed = 0;   // rocks removed so far

        for (int i = 0; i <= N; ++i) {
            if (d[i] - last < mid) {
                ++removed;     // too close to the previous kept rock
            } else {
                last = d[i];   // this rock can be kept
            }
        }

        if (removed <= M) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    printf("%d\n", ans);
    return 0;
}
