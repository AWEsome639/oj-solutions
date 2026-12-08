// LOJ 10178  "Journey"  (Yiben Tong 5.5, example 4; original: POI 2004)
//
// Task.  n stations on a circular road.  Station i holds p_i litres of fuel
// and the leg from station i to station i+1 (indices are taken mod n) has
// length d_i kilometres.  One litre drives one kilometre.  Starting at a
// station with an empty tank, the driver takes ALL fuel of every station he
// reaches (the starting station included) and must never run dry while
// completing exactly one lap, clockwise OR counterclockwise (the direction
// may be chosen separately for each starting station).  For every station
// print TAK (a legal lap exists) or NIE (it does not).
//
// ---------------------------------------------------------------------------
// 1) One direction.  Put a_i = p_i - d_i and repeat the circle into the
//    doubled array a[0 .. 2n-1].  Start clockwise at station i.  After
//    visiting stations i, i+1, ..., i+k (0 <= k <= n-1) and driving the leg
//    from station i+k to station i+k+1 the tank contains exactly
//
//        F_k = sum_{t=0..k} a_{i+t} = S[i+k+1] - S[i],
//
//    where S[0] = 0 and S[t+1] = S[t] + a[t mod n]  (so S is needed up to
//    index 2n).  Fuel is consumed nowhere else and nothing forces us to stop
//    early, hence the lap is legal if and only if F_k >= 0 for all k, i.e.
//
//        min_{j = i+1 .. i+n} S[j] >= S[i].                    (key (*))
//
//    For all i together, (*) is evaluated in O(n) with a monotone deque over
//    a sliding window of width n: indices are kept in increasing order and
//    their S-values in increasing order, so the front is the minimum of the
//    current window.  Every index enters and leaves the deque once, so the
//    amortised cost is O(1) per station.  The window for start i is exactly
//    [i+1, i+n] (n terms: the n legs of the lap); when i grows by one the
//    window loses i+1 and gains i+n+1.
//
// 2) The other direction.  Walk the circle in the opposite order.  Position t
//    of the "mirrored" circle is station (n - t) mod n; the next position is
//    station s-1, and the distance from station s to station s-1 is
//    d[(s-1) mod n] because d[j] is the length of the (undirected) edge
//    j -- j+1.  Therefore
//
//        p2[t] = p[(n-t) mod n],       d2[t] = d[(n-t-1) mod n]
//
//    turn a counterclockwise lap into an ordinary clockwise lap of the
//    mirrored circle, which the very same routine handles.  Station s sits at
//    position (n - s) mod n of the mirrored circle, and the answer for s is
//    "ok1[s] or ok2[(n-s) mod n]".
//
// 3) Why both directions are really needed (explicit counterexample, n = 3):
//        p = 1 1 2,   d = 1 2 1.
//    Clockwise only station 2 survives: from 0 the tank is 1-1 = 0 after the
//    first leg, then 0+1-2 = -1; from 1 it is 1-2 = -1 immediately; from 2:
//    2-1 = 1, 1+1-1 = 1, 1+1-2 = 0.  Counterclockwise every station works:
//    all balances are exactly 0 (e.g. from 0: 1-1, +2-2, +1-1).  Hence the
//    correct output is TAK TAK TAK while a clockwise-only program prints
//    NIE NIE TAK.  So neither direction may be skipped.
//
// Bounds / overflow.  n <= 1e6, 0 <= p_i <= 2e9, 1 <= d_i <= 2e9.  Every
// S[j] is a sum of at most n terms of absolute value <= 2e9, so
// |S[j]| <= 2e15, far inside int64 (9.22e18).  No product is ever formed.
// int was deliberately not used: an int prefix sum overflows once the running
// total passes 2^31-1.  No shift by a variable amount, no floating point, no
// modular arithmetic (no inverse is needed), and nothing is clamped: every
// value compared is the exact mathematical one.
//
// Complexity.  Two passes over 2n prefix values, ~4n deque operations:
// O(n) time, O(n) memory (four station arrays, doubled prefix array, deque).
//
// Verified (see work/easy/loj10178_verify.md): official sample; exhaustive
// small cases against an independent O(n^2) simulator; randomised stress on
// tight and wide ranges; structured boundary cases; ASan+UBSan at n = 1e6;
// 9 killed mutants plus 2 equivalent mutants; explicit counterexamples; the
// source file is pure ASCII.

#include <cstdio>

namespace {

const int MAXN = 1000000;

int n;
long long p[MAXN];    // p[i]: fuel at station i
long long d[MAXN];    // d[i]: distance from station i to station i+1 (mod n)
long long p2[MAXN];   // mirrored circle: position t is station (n-t) mod n
long long d2[MAXN];   // its legs, see comment 2 above
long long S[2 * MAXN + 1];   // S[t] = sum of a[0..t-1], a[t] = p[t%n]-d[t%n]
int dq[2 * MAXN + 1];        // monotone deque of indices into S, S increasing
char ok1[MAXN], ok2[MAXN];   // per-station feasibility of either direction
char out[4 * MAXN + 8];      // "TAK\n"/"NIE\n" lines, 4 bytes each

// Fast integer reader: input can be ~22 MB (2*10^6 numbers of <= 10 digits).
int readInt() {
    static char buf[1 << 16];
    static int pos = 0, len = 0;
    int x = 0;
    char c;
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        c = buf[pos++];
        if (c >= '0' && c <= '9') { x = c - '0'; break; }
    }
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return x;
        }
        c = buf[pos++];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
    }
    return x;
}

// For every station of the circle (fp, fd) decide whether a clockwise lap is
// possible from it.  fp[i] = fuel, fd[i] = length of leg i -> i+1.
void clockwise(const long long* fp, const long long* fd, char* ok) {
    const int m = 2 * n;
    S[0] = 0;
    for (int t = 0; t < m; ++t) {
        S[t + 1] = S[t] + fp[t % n] - fd[t % n];
    }
    int head = 0, tail = 0;
    // Window of start i = 0 is [1, n].
    for (int j = 1; j <= n; ++j) {
        while (head < tail && S[dq[tail - 1]] >= S[j]) --tail;
        dq[tail++] = j;
    }
    for (int i = 0; i < n; ++i) {
        while (head < tail && dq[head] < i + 1) ++head;   // drop i (left edge)
        ok[i] = (S[dq[head]] >= S[i]) ? (char)1 : (char)0;  // key (*)
        if (i + 1 < n) {
            const int j = i + n + 1;                        // new right edge
            while (head < tail && S[dq[tail - 1]] >= S[j]) --tail;
            dq[tail++] = j;
        }
    }
}

}  // namespace

int main() {
    n = readInt();
    if (n <= 0) return 0;                       // only defensive; n >= 3
    for (int i = 0; i < n; ++i) {
        p[i] = (long long)readInt();
        d[i] = (long long)readInt();
    }

    clockwise(p, d, ok1);

    // Mirror the circle to test the counterclockwise direction (comment 2).
    for (int t = 0; t < n; ++t) {
        p2[t] = p[(n - t) % n];
        d2[t] = d[(n - t - 1 + n) % n];
    }
    clockwise(p2, d2, ok2);

    int len = 0;
    for (int i = 0; i < n; ++i) {
        const bool can = ok1[i] || ok2[(n - i) % n];
        if (can) {
            out[len++] = 'T'; out[len++] = 'A'; out[len++] = 'K';
        } else {
            out[len++] = 'N'; out[len++] = 'I'; out[len++] = 'E';
        }
        out[len++] = '\n';
    }
    fwrite(out, 1, (size_t)len, stdout);
    return 0;
}
