// Hydro pid: /p/luogu-P5557   (Luogu P5557) -- "Travel"
// Tag: binary lifting.  C++14, standard IO only, ASCII only.
//
// ============================= DERIVATION =============================
// MODEL
//   The input is a function a: {1..n} -> {1..n}.  One unit of time walks
//   out of the current city along its only designed road, so from S the
//   walk after t units of time stands on the t-th iterate a^t(S).  The
//   statement does not actually make the graph strongly connected (the
//   official sample is not: 1 can never reach 7), so we handle the
//   general functional graph, i.e. every vertex has out-degree exactly 1.
//
// SHAPE OF A FUNCTIONAL GRAPH
//   Walking from any vertex, the visited set must repeat after at most n
//   steps, hence the walk is a finite tail followed by a directed cycle.
//   For every vertex u let
//       depth[u] = arcs from u to the first cycle vertex on its walk
//                  (depth[u] = 0 exactly when u lies on a cycle),
//       clen [u] = length of the cycle that u eventually enters.
//   If t <= depth[u] the walk has not touched the cycle yet and the
//   answer is simply the t-th successor of u.  Otherwise the walk spends
//   depth[u] steps to reach entry(u) = a^{depth[u]}(u), which is a cycle
//   vertex, and then rotates on that cycle forever, so the answer is
//       entry(u) advanced by (t - depth[u]) mod clen[u] steps.
//   Both "t-th successor" and "advance by d" are the same operation, done
//   with binary lifting up[k][u] = a^(2^k)(u) in O(log n).
//
// THE EXPONENT
//   The sample explanation shows t = t1^{t2} (2^2 = 4 steps, 7^1 = 7
//   steps, 1^1 = 1 step), a power, and t1,t2 <= 1e9, so t can be far
//   outside 64-bit range.  Only two facts about t are ever required:
//     (a) whether t <= depth[u], in which case t must be small and the
//         exact value is needed;
//     (b) t mod clen[u] in the other case.
//   For (a) we build t with saturation at LIM = n + 1 and stop as soon
//   as the running value exceeds LIM.  Since t1 >= 2 the value at least
//   doubles per multiplication, so at most ceil(log2(LIM)) <= 19
//   multiplications are executed; t1 == 1 (1^anything == 1) and t1 == 0
//   are special-cased first, therefore the loop can never spin for
//   t2 = 1e9 iterations.  A saturated t is > n >= depth[u], which is
//   exactly the condition "the walk is already on the cycle".
//   For (b) we compute pow(t1, t2) mod clen[u] by fast modular
//   exponentiation in O(log t2).  In that branch t > depth[u], so
//   t - depth[u] >= 0 and the modular subtraction is well defined:
//       (t - depth[u]) mod c
//         = (pow(t1,t2) mod c - depth[u] mod c + c) mod c.
//   When t is small but still larger than depth[u] we subtract exactly,
//   which also keeps the arithmetic free of any overflow risk.
//
// JUMP SIZES
//   depth[u] <= n - 1 and the cycle advance is < clen[u] <= n, so every
//   jump argument is < n <= 400000 < 2^19; MAXLOG = 20 levels (bits
//   0..19) are more than enough.
//
// COMPLEXITY
//   Preprocessing: Kahn peeling O(n) (finds the cycle vertices), cycle
//   labelling O(n), lifting table O(n log n).
//   Per query: O(log n) jumps + O(log t2) for the modular power.
//   Total time O((n + m) log n) with tiny constants, and
//   memory O(n log n) = 20 * 400000 * 4 B = 32 MB for the jump table,
//   far below the 500 MiB limit.
// =====================================================================

#include <bits/stdc++.h>
using namespace std;

namespace {

const int MAXN = 400005;   // n <= 400000 per statement
const int MAXLOG = 20;     // 2^19 = 524288 > n, so 20 rows suffice

int nxtArr[MAXN];
int indeg[MAXN];
int depthArr[MAXN];
int clen[MAXN];
int cycPos[MAXN];
int peel[MAXN];
int upTab[MAXLOG][MAXN];

// ---- fast input ------------------------------------------------------
class FastIn {
public:
    FastIn() : len_(0), pos_(0) {}
    bool readInt(long long &out) {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
        if (c == -1) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = gc(); }
        long long v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
        out = neg ? -v : v;
        return true;
    }
private:
    inline int gc() {
        if (pos_ == len_) {
            len_ = (int)fread(buf_, 1, SZ, stdin);
            pos_ = 0;
            if (len_ <= 0) return -1;
        }
        return (unsigned char)buf_[pos_++];
    }
    static const int SZ = 1 << 16;
    char buf_[SZ];
    int len_, pos_;
};

// ---- fast output -----------------------------------------------------
char wbuf[1 << 16];
int wlen = 0;

inline void wflush() {
    if (wlen) { fwrite(wbuf, 1, (size_t)wlen, stdout); wlen = 0; }
}

inline void wint(int x) {
    char tmp[12];
    int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x > 0) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) wbuf[wlen++] = tmp[--k];
    wbuf[wlen++] = '\n';
    if (wlen > (1 << 16) - 16) wflush();
}

// t-th successor of u, requires 0 <= k < 2^MAXLOG
inline int jumpUp(int u, long long k) {
    int b = 0;
    while (k > 0) {
        if (k & 1LL) u = upTab[b][u];
        k >>= 1;
        ++b;
    }
    return u;
}

// b^e mod m, m >= 1
inline long long powMod(long long b, long long e, long long m) {
    if (m == 1) return 0;
    long long r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1LL) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

}  // namespace

int main() {
    FastIn in;
    long long tmp;

    if (!in.readInt(tmp)) return 0;
    int n = (int)tmp;                       // number of cities

    for (int i = 1; i <= n; ++i) {
        in.readInt(tmp);
        nxtArr[i] = (int)tmp;
        ++indeg[nxtArr[i]];
    }

    // ---- Kahn peeling: vertices left with indeg > 0 are on cycles ----
    int head = 0, tail = 0;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0) peel[tail++] = i;

    while (head < tail) {
        int u = peel[head++];
        int v = nxtArr[u];
        if (--indeg[v] == 0) peel[tail++] = v;
    }

    // ---- label every cycle: cycPos = position, clen = length ---------
    for (int i = 1; i <= n; ++i)
        if (indeg[i] > 0) cycPos[i] = -1;

    for (int i = 1; i <= n; ++i) {
        if (indeg[i] > 0 && cycPos[i] == -1) {
            int len = 0, u = i;
            do { cycPos[u] = len++; u = nxtArr[u]; } while (u != i);
            u = i;
            do { clen[u] = len; u = nxtArr[u]; } while (u != i);
        }
    }

    // ---- depth / cycle length for the tail vertices ------------------
    // peel[] is a topological order of the forest (parent a[u] is peeled
    // later, or lies on a cycle), so the reverse order is safe.
    for (int i = tail - 1; i >= 0; --i) {
        int u = peel[i];
        int v = nxtArr[u];
        depthArr[u] = depthArr[v] + 1;
        clen[u] = clen[v];
    }

    // ---- binary lifting table ----------------------------------------
    for (int i = 1; i <= n; ++i) upTab[0][i] = nxtArr[i];
    for (int k = 1; k < MAXLOG; ++k) {
        const int *prev = upTab[k - 1];
        int *cur = upTab[k];
        for (int i = 1; i <= n; ++i) cur[i] = prev[prev[i]];
    }

    // ---- answer the queries ------------------------------------------
    if (!in.readInt(tmp)) { wflush(); return 0; }
    int m = (int)tmp;

    const long long LIM = (long long)n + 1;   // saturation threshold

    for (int q = 0; q < m; ++q) {
        long long s, t1, t2;
        in.readInt(s);
        in.readInt(t1);
        in.readInt(t2);

        int u = (int)s;

        // saturated exact value of t = t1^t2 (exact when <= LIM)
        bool exact = true;
        long long t = 1;
        if (t1 == 1) {
            t = 1;                        // 1^anything == 1
        } else if (t1 == 0) {
            t = (t2 == 0) ? 1 : 0;
        } else {                          // t1 >= 2: at most 19 rounds
            for (long long k = 0; k < t2; ++k) {
                t *= t1;
                if (t > LIM) { exact = false; break; }
            }
        }

        int ans;
        if (exact && t <= (long long)depthArr[u]) {
            // the whole walk stays on the tree part
            ans = jumpUp(u, t);
        } else {
            // the walk enters its cycle, then rotates on it
            int c = clen[u];
            int entry = jumpUp(u, depthArr[u]);
            long long delta;
            if (exact) {
                delta = (t - (long long)depthArr[u]) % (long long)c;
            } else {
                long long tmod = powMod(t1 % (long long)c, t2, (long long)c);
                delta = (tmod - (long long)(depthArr[u] % c) + (long long)c)
                        % (long long)c;
            }
            ans = jumpUp(entry, delta);
        }
        wint(ans);
    }
    wflush();
    return 0;
}
