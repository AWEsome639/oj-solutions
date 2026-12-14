// Hydro luogu-P2698 / Luogu P2698 [USACO12MAR] Flowerpot S
//
// Model:
//   A drop starting at (x, y) falls at speed 1, so it reaches the x-axis after
//   exactly y seconds and lands at coordinate x. A pot placed as [L, L+W]
//   catches every drop whose x lies in that interval. Among the caught drops,
//   the first one lands after min(y) seconds and the last one after max(y)
//   seconds, so the required time gap is max(y) - min(y) >= D.
//
// Reduction:
//   Sort the drops by x. Any pot catches a contiguous block of that order.
//   Only the current block's max y and min y matter, so we need the smallest
//   x[r] - x[l] over all blocks with max(y) - min(y) >= D.
//
// Two pointers + monotonic deques:
//   Grow r to the right and keep y-min / y-max deques for the window [l, r].
//   While the window is valid, the current width x[r] - x[l] is a candidate;
//   then drop x[l] and advance l, which can only make later widths smaller.
//   Every index enters and leaves each deque once, so after sorting the scan
//   is O(N). Total O(N log N) time (sort) and O(N) extra memory.
//
// Answer is -1 when no window ever reaches a y-range of at least D.

#include <algorithm>
#include <cstdio>
#include <deque>
#include <vector>

struct Drop {
    int x;
    int y;
};

static bool byX(const Drop &a, const Drop &b) {
    if (a.x != b.x) return a.x < b.x;
    return a.y < b.y;
}

int main() {
    int n = 0;
    int d = 0;
    if (scanf("%d %d", &n, &d) != 2) return 0;

    std::vector<Drop> a(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &a[i].x, &a[i].y);
    }
    std::sort(a.begin(), a.end(), byX);

    std::deque<int> qmax;  // indices, y decreasing from front to back
    std::deque<int> qmin;  // indices, y increasing from front to back
    long long best = -1;
    int l = 0;

    for (int r = 0; r < n; ++r) {
        while (!qmax.empty() && a[qmax.back()].y <= a[r].y) qmax.pop_back();
        qmax.push_back(r);
        while (!qmin.empty() && a[qmin.back()].y >= a[r].y) qmin.pop_back();
        qmin.push_back(r);

        // The window [l, r] is valid; every valid position of l is tried.
        while (l <= r && a[qmax.front()].y - a[qmin.front()].y >= d) {
            long long width = (long long)a[r].x - a[l].x;
            if (best < 0 || width < best) best = width;
            if (qmax.front() == l) qmax.pop_front();
            if (qmin.front() == l) qmin.pop_front();
            ++l;
        }
    }

    printf("%lld\n", best);
    return 0;
}
