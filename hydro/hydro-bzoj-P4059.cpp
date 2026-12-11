// BZOJ P4059 [Cerc2012] Non-boring sequences
// A sequence is non-boring iff every contiguous subarray contains some value
// that appears exactly once inside that subarray.
//
// Key observation: if position p is unique in [l, r], then every subarray of
// [l, r] that contains p is automatically fine (p stays unique there).  So the
// whole range is non-boring iff it has a unique position p and both [l, p-1]
// and [p+1, r] are non-boring.  If no unique position exists, [l, r] itself is
// a counterexample, so the answer is boring.
//
// pre[i] / nxt[i] = previous / next position with the same value.  Position i
// is unique in [l, r] iff pre[i] < l and nxt[i] > r.  We scan a segment from
// both ends at the same time, which keeps the total work O(n log n) over the
// whole divide-and-conquer (the scanned prefix is charged to the smaller side
// of the split).  An explicit stack avoids deep recursion on adversarial input.

#include <cstdio>
#include <vector>
#include <algorithm>
#include <utility>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        std::vector<int> a(n + 2);
        for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

        // Coordinate compression (values up to 1e9, only order matters).
        std::vector<int> vals(a.begin() + 1, a.begin() + n + 1);
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
        int m = (int)vals.size();
        std::vector<int> c(n + 2);
        for (int i = 1; i <= n; ++i) {
            c[i] = (int)(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        }

        // pre[i] = previous equal position (0 if none).
        std::vector<int> pre(n + 2, 0), nxt(n + 2, n + 1), last(m + 2, 0);
        for (int i = 1; i <= n; ++i) {
            pre[i] = last[c[i]];
            last[c[i]] = i;
        }
        // nxt[i] = next equal position (n+1 if none).
        for (int i = 1; i <= m; ++i) last[i] = n + 1;
        for (int i = n; i >= 1; --i) {
            nxt[i] = last[c[i]];
            last[c[i]] = i;
        }

        std::vector<std::pair<int, int> > st;
        st.push_back(std::make_pair(1, n));
        bool ok = true;
        while (!st.empty() && ok) {
            int l = st.back().first;
            int r = st.back().second;
            st.pop_back();
            if (l >= r) continue;  // length 0 or 1 is always fine

            // Look for a position that occurs exactly once inside [l, r].
            int i = l, j = r, p = -1;
            while (i <= j) {
                if (pre[i] < l && nxt[i] > r) { p = i; break; }
                if (i != j && pre[j] < l && nxt[j] > r) { p = j; break; }
                ++i;
                --j;
            }
            if (p < 0) {  // [l, r] itself has no unique element
                ok = false;
                break;
            }
            if (l <= p - 1) st.push_back(std::make_pair(l, p - 1));
            if (p + 1 <= r) st.push_back(std::make_pair(p + 1, r));
        }
        if (ok) printf("non-boring\n");
        else printf("boring\n");
    }
    return 0;
}
