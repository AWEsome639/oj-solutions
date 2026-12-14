// Hydro problem luogu-P2216 -- "[HAOI2007] Ideal Square"
//
// Statement (hydro.ac mirror, fetched 2026-12-08; hk3.hydro.ac is behind
// Cerberus, so the second domain was used):
//   Given an a x b matrix of nonnegative integers (2 <= a, b <= 1000) and
//   n <= 100 (n <= a, n <= b), choose an n x n square region and minimise
//   (maximum - minimum) inside it. Print that minimum difference.
//   The official sample is
//       5 4 2
//       1 2 5 6
//       0 17 16 0
//       16 17 2 1
//       2 10 2 1
//       1 2 2 2
//   and the answer is 1. The winning square is rows 3..4, columns 3..4,
//   whose four entries are {2, 1, 2, 1}.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Step 1 -- the 1-D building block: sliding-window minimum in O(length).
//   Keep a deque of indices whose values are strictly increasing from front
//   to back. To append index j, pop the back while its value is >= x[j]:
//   those elements can never be the minimum again, because x[j] is smaller
//   and newer. Then drop the front while it has fallen out of the window.
//   The front is now the minimum of the last n entries.
//   Every index is pushed once and popped at most once, so one row costs
//   O(b). The maximum is the mirror image (pop the back while value <= x[j]),
//   giving two deques with the same amortised bound.
//
// Step 2 -- factor the square into two 1-D passes.
//   For a square S = I x J with |I| = |J| = n, min and max distribute over
//   the Cartesian product:
//        min_{i in I, j in J} x[i][j] = min_{i in I} ( min_{j in J} x[i][j] )
//        max_{i in I, j in J} x[i][j] = max_{i in I} ( max_{j in J} x[i][j] )
//   This is exactly the associativity of min/max, so we may collapse columns
//   first and rows second (or the other way round):
//     (a) for every row i run the 1-D window over its b entries, storing
//         rowMin[i][k] and rowMax[i][k] for k = 0 .. b-n; this array is
//         a x (b-n+1);
//     (b) for every column k of that array run the same 1-D window over its
//         a entries; the window ending at row i then holds, simultaneously,
//         the minimum and the maximum of the n x n square whose bottom row
//         is i and whose left column is k.
//   The answer is the smallest max - min seen in pass (b).
//
// Step 3 -- stream the input.
//   Pass (a) consumes one row at a time, so the raw a x b matrix is never
//   stored. Peak storage is the two a x (b-n+1) int arrays, which is at most
//   2 * 1000 * 1000 * 4 bytes = 8 MB.
//
// Step 4 -- bounds.
//   Entries are <= 1e9, hence max - min <= 1e9, which fits comfortably in a
//   signed 32-bit int; no long long is needed, and the initial answer is
//   INT_MAX because a valid square always exists.
//
// Complexity: O(a*b) time, O(a*(b-n+1)) memory (<= 8 MB for the limits).

#include <climits>
#include <cstdio>
#include <vector>

namespace {

const int BUFSZ = 1 << 20;
char inbuf[BUFSZ];
int inpos = 0;
int inlen = 0;

// Buffered character input; 1e6 integers make getchar() too slow.
inline int getChar() {
    if (inpos == inlen) {
        inlen = static_cast<int>(fread(inbuf, 1, BUFSZ, stdin));
        inpos = 0;
        if (inlen <= 0) return EOF;
    }
    return static_cast<unsigned char>(inbuf[inpos++]);
}

// Read one signed integer, skipping whitespace. Returns false at EOF.
inline bool readInt(int &out) {
    int c = getChar();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = getChar();
    if (c == EOF) return false;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = getChar();
    }
    long long value = 0;
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        c = getChar();
    }
    out = static_cast<int>(value * sign);
    return true;
}

const int MAXB = 1005;  // b <= 1000
int row[MAXB];          // scratch: one input row
int qmin[MAXB];         // deque of column indices for the row minimum
int qmax[MAXB];         // deque of column indices for the row maximum
int cmin[MAXB];         // deque of row indices for the column minimum
int cmax[MAXB];         // deque of row indices for the column maximum

}  // namespace

int main() {
    int a = 0, b = 0, n = 0;
    if (!readInt(a) || !readInt(b) || !readInt(n)) return 0;

    const int width = b - n + 1;  // number of n-wide windows per row
    std::vector<int> rowMin(static_cast<size_t>(a) * width);
    std::vector<int> rowMax(static_cast<size_t>(a) * width);

    // Pass (a): horizontal windows, one row at a time.
    for (int i = 0; i < a; ++i) {
        for (int j = 0; j < b; ++j) readInt(row[j]);

        int hmin = 0, tmin = 0;  // row minimum deque, [hmin, tmin)
        int hmax = 0, tmax = 0;  // row maximum deque, [hmax, tmax)
        for (int j = 0; j < b; ++j) {
            while (tmin > hmin && row[qmin[tmin - 1]] >= row[j]) --tmin;
            qmin[tmin++] = j;
            while (qmin[hmin] < j - n + 1) ++hmin;

            while (tmax > hmax && row[qmax[tmax - 1]] <= row[j]) --tmax;
            qmax[tmax++] = j;
            while (qmax[hmax] < j - n + 1) ++hmax;

            if (j >= n - 1) {
                const size_t at = static_cast<size_t>(i) * width + (j - n + 1);
                rowMin[at] = row[qmin[hmin]];
                rowMax[at] = row[qmax[hmax]];
            }
        }
    }

    // Pass (b): vertical windows over the collapsed array.
    int answer = INT_MAX;
    for (int k = 0; k < width; ++k) {
        int hmin = 0, tmin = 0;
        int hmax = 0, tmax = 0;
        for (int i = 0; i < a; ++i) {
            const size_t at = static_cast<size_t>(i) * width + k;
            const int vmin = rowMin[at];
            const int vmax = rowMax[at];

            while (tmin > hmin && rowMin[static_cast<size_t>(cmin[tmin - 1]) * width + k] >= vmin) --tmin;
            cmin[tmin++] = i;
            while (cmin[hmin] < i - n + 1) ++hmin;

            while (tmax > hmax && rowMax[static_cast<size_t>(cmax[tmax - 1]) * width + k] <= vmax) --tmax;
            cmax[tmax++] = i;
            while (cmax[hmax] < i - n + 1) ++hmax;

            if (i >= n - 1) {
                const int lo = rowMin[static_cast<size_t>(cmin[hmin]) * width + k];
                const int hi = rowMax[static_cast<size_t>(cmax[hmax]) * width + k];
                if (hi - lo < answer) answer = hi - lo;
            }
        }
    }

    printf("%d\n", answer);
    return 0;
}
