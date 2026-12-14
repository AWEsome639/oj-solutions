// bzoj#P2565 / Hydro 2115 - longest double palindrome substring.
// Find max |X|+|Y| over all splits S = ... with X a palindrome suffix
// ending at position i and Y a palindrome prefix starting at i+1.
//
// For every split i we independently want the longest palindrome ending
// at i (end[i]) and the longest palindrome starting at i+1 (start[i+1]),
// because the two parts are independent once the split is fixed.
//
// A palindrome is identified by its center.  Use a doubled key K:
//   odd  center c (character c):      K = 2*c,     length ending at i = 2*i-K+1
//   even center c (gap c-1 | c):      K = 2*c-1,   length ending at i = 2*i-K+1
// For a fixed end i the length grows when K shrinks, so end[i] is given by
// the smallest K whose palindrome still reaches i.  Centers become able to
// reach i in increasing K order as i grows, so a FIFO queue holds them in
// K order; expired heads are popped (they never become valid again), and
// the first non-expired head is the best center.  start[] is the mirror
// sweep: the largest valid K wins, again a FIFO queue in decreasing K order.
// Total time O(n): Manacher is O(n) and every center enters/leaves once.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static char s[100005];
static int d1[100005];   // odd radius: s[i-k+1..i+k-1] palindrome for k<=d1[i]
static int d2[100005];   // even radius: s[i-k..i+k-1] palindrome for k<=d2[i]
static int endlen[100005];
static int startlen[100005];
static int q[200005];    // doubled keys K, at most 2n entries per sweep

int main() {
    if (scanf("%100000s", s) != 1) return 0;
    int n = (int)strlen(s);

    // ---- Manacher, odd palindromes ----
    {
        int l = 0, r = -1;                 // current rightmost palindrome [l,r]
        for (int i = 0; i < n; i++) {
            int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
            d1[i] = k;
            if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
        }
    }
    // ---- Manacher, even palindromes (center between i-1 and i) ----
    {
        int l = 0, r = -1;
        for (int i = 0; i < n; i++) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
            d2[i] = k;
            if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
        }
    }

    // ---- end[i]: longest palindrome ending at i ----
    // Queue order is increasing K: even center i (2i-1) then odd center i (2i).
    {
        int head = 0, tail = 0;
        for (int i = 0; i < n; i++) {
            if (i >= 1) q[tail++] = 2 * i - 1;   // even center c=i
            q[tail++] = 2 * i;                   // odd center c=i
            while (head < tail) {
                int K = q[head], c, right;
                if (K & 1) { c = (K + 1) >> 1; right = c + d2[c] - 1; }
                else       { c = K >> 1;       right = c + d1[c] - 1; }
                if (right < i) ++head;           // expired forever
                else break;
            }
            int best = 1;                        // single character always works
            if (head < tail) best = 2 * i - q[head] + 1;
            endlen[i] = best;
        }
    }

    // ---- start[j]: longest palindrome starting at j ----
    // Sweep right to left, queue order is decreasing K: even c=j+1 then odd c=j.
    {
        int head = 0, tail = 0;
        for (int j = n - 1; j >= 0; j--) {
            if (j + 1 <= n - 1) q[tail++] = 2 * (j + 1) - 1;  // even center c=j+1
            q[tail++] = 2 * j;                                // odd center c=j
            while (head < tail) {
                int K = q[head], c, left;
                if (K & 1) { c = (K + 1) >> 1; left = c - d2[c]; }
                else       { c = K >> 1;       left = c - d1[c] + 1; }
                if (left > j) ++head;            // expired forever
                else break;
            }
            int best = 1;
            if (head < tail) best = q[head] - 2 * j + 1;
            startlen[j] = best;
        }
    }

    int ans = 0;
    for (int i = 0; i + 1 < n; i++)
        ans = max(ans, endlen[i] + startlen[i + 1]);
    printf("%d\n", ans);
    return 0;
}
