// LibreOJ 2164 / POI 2011 R2 "Temperature"
//
// Input: n days; day i has an interval [x_i, y_i] of possible temperatures.
// Output: the length of the longest contiguous block of days for which there
// exists a non-decreasing sequence t_i with x_i <= t_i <= y_i on the block.
// Constraints: 1 <= n <= 1e6, -1e9 <= x_i <= y_i <= 1e9.
// If a sequence is non-decreasing, "a day is not colder than the previous
// day" holds for every adjacent pair, so a valid block is exactly a block on
// which such a sequence exists.
//
// Lemma 1 (greedy feasibility).
// For a fixed block [l, r] let g_l = x_l and g_i = max(g_{i-1}, x_i) for
// i > l.  If g_i <= y_i for every i in [l, r], then t_i = g_i is valid:
// it is non-decreasing and x_i <= g_i <= y_i.  Conversely, every valid t
// satisfies t_i >= g_i by induction (t_l >= x_l = g_l, and if
// t_{i-1} >= g_{i-1} then t_i >= t_{i-1} and t_i >= x_i, so
// t_i >= max(g_{i-1}, x_i) = g_i).  Therefore no valid t can exist if some
// g_i > y_i.  Hence
//     [l, r] is feasible  <=>  max(x_l, ..., x_i) <= y_i for all i in [l, r].
//
// Lemma 2 (two pointers).
// Feasibility is prefix-closed: if [l, r] is feasible then [l, r-1] is
// feasible.  Scanning r from left to right, the minimal feasible left
// endpoint never moves left.  When day r is appended, all older constraints
// stay true; only max(x_l, ..., x_r) <= y_r can fail.  If it fails, let p be
// the rightmost index in [l, r] with x_p > y_r.  Every start l' <= p still
// contains p, so it is infeasible.  The start p + 1 satisfies the new
// constraint, and for every older i the maximum over [p+1, i] is at most the
// old maximum over [l, i], so all older constraints still hold.  Thus the new
// minimal left endpoint is exactly p + 1.
//
// A monotone deque of indices with strictly decreasing x-values maintains
// the current window maximum at its front:
//   * on arrival of x_r, pop the back while its value is <= x_r.  Such an
//     index can never be the maximum of a future window containing r, and it
//     is not needed for the left boundary: x_r >= its value, while the input
//     guarantees x_r <= y_r, so this old index is not a violation for day r.
//   * while the front value is > y_r, the front is the current rightmost
//     not-yet-removed violation; set l = front_index + 1 and pop it.  After
//     the loop every value still in the deque is <= y_r, so [l, r] is
//     feasible.  Popping the front one at a time visits violations from
//     oldest to newest, ending exactly at the rightmost one.
// A single day is always feasible because x_r <= y_r.  The answer is the
// maximum of r - l + 1 over all r.
//
// Each index is pushed once and popped at most once from either end, so the
// time complexity is O(n) and the memory complexity is O(n) (two int arrays,
// about 8 MB for n = 1e6, within the 32 MiB limit).
//
// Local verification (not submitted):
//   * official sample byte-for-byte;
//   * independent brute force for many small random cases, including an
//     exhaustive definition-level checker that tries all temperature
//     assignments on tiny value ranges;
//   * self-made counterexamples for every branch of the two-pointer logic;
//   * AddressSanitizer + UndefinedBehaviorSanitizer at n = 1e6;
//   * custom input buffer regression with -DBUF=13.

#include <bits/stdc++.h>
#include <cmath>
using namespace std;

#ifndef BUF
#define BUF (1 << 16)
#endif

class FastScanner {
    char buf[BUF];
    int len;
    int pos;
    int getChar() {
        if (pos == len) {
            len = (int)fread(buf, 1, BUF, stdin);
            pos = 0;
            if (len == 0) return -1;
        }
        return (unsigned char)buf[pos++];
    }

public:
    FastScanner() : len(0), pos(0) {}
    bool readInt(int &out) {
        int c = getChar();
        while (c != -1 && c != '-' && (c < '0' || c > '9')) c = getChar();
        if (c == -1) return false;
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }
        int v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = getChar();
        }
        out = v * sign;
        return true;
    }
};

static const int MAXN = 1000000 + 5;
static int x[MAXN];
static int dq[MAXN];

int main() {
    FastScanner fs;
    int n;
    if (!fs.readInt(n)) return 0;

    int head = 0;
    int tail = 0;
    int left = 0;
    int ans = 0;

    for (int r = 0; r < n; ++r) {
        int xv, yv;
        fs.readInt(xv);
        fs.readInt(yv);
        x[r] = xv;

        while (tail > head && x[dq[tail - 1]] <= xv) --tail;
        dq[tail++] = r;

        while (tail > head && x[dq[head]] > yv) {
            left = dq[head] + 1;
            ++head;
        }

        int len = r - left + 1;
        if (len > ans) ans = len;
    }

    printf("%d\n", ans);
    return 0;
}
