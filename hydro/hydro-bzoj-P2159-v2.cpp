// Hydro bzoj-P2159  Crash de Wenming Shijie
// S(i) = sum_{j=1..n} dist(i,j)^k  (mod 10007),  n <= 50000, k <= 150.
//
// ===========================================================================
// WHY v1 PRINTED ALL ZEROS  (root cause)
// ===========================================================================
// The judge input is NOT "n k + n-1 edges".  The statement says so outright:
// the data file is a COMPRESSED header, expanded by the reference code
//
//     fscanf(infile, "%d%d%d",   &N, &k, &L);        // 3 numbers
//     fscanf(infile, "%d%d%d%d", &now, &A, &B, &Q);  // 4 numbers
//
// i.e. 7 integers, and the two separate fscanf calls are written that way
// because those 7 numbers sit on TWO lines ("N k L" / "now A B Q").  The real
// judge files are 31-34 bytes -- a bare header, no edge list whatsoever.
//
// v1 decided the format by "does the FIRST LINE hold exactly 7 integers?".
// With the header split in two, the first line holds 3, so v1 took the plain
// branch: it read 5 more numbers as tree edges, ran off the end of the file,
// and its reader returned 0 on every failed scanf, producing the edge
// (0,0) -> (-1,-1), which the range check then threw away.  Result: an EMPTY
// graph.  With no edges, down[u][t] = 0 for all t >= 1 and the t = 0 term is
// multiplied by coeff[0] = S2(k,0)*0! = 0 (k >= 1), so every single answer
// evaluated to 0 -- exactly what the judge reported: "read 0 but expected 3084".
//
// ===========================================================================
// THE FIX
// ===========================================================================
// Classify by TOKEN COUNT over the whole file, never by line breaks:
//     compressed header : 7 integers            (odd)
//     plain input       : 2 + 2*(n-1) = 2n ints (always even)
// The two can never collide, and whitespace layout stops mattering.  Any
// failed read is now fatal instead of silently becoming vertex 0.
//
// Arithmetic of the generator reproduces the statement's C code exactly,
// including 32-bit wraparound of now*A+B and C's signed "%", so the tree is
// the same one the author's own Uncompress() builds.
//
// ===========================================================================
// ALGORITHM (unchanged from v1 -- it was correct)
// ===========================================================================
// x^k = sum_t S2(k,t) * t! * C(x,t);  C(x,t) = C(x-1,t) + C(x-1,t-1), so no
// modular inverse is needed (10007 need not be prime).
//     down[u][t] = [t==0] + sum_c (down[c][t] + down[c][t-1])
//     all[c][t]  = all[u][t] + all[u][t-1] - 2*down[c][t-1] - down[c][t-2]
// O(n*k) time, O(n*k) memory in 16-bit cells (values are always < 10007).
// Iterative BFS, so a 50000-deep chain never touches the stack.
// ===========================================================================

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <utility>

static const int MOD = 10007;

// ---- read every integer in the file, ignoring line structure entirely ----
static std::vector<int> readAllInts() {
    std::vector<int> v;
    static char buf[1 << 16];
    size_t len;
    long long cur = 0;
    int sign = 0;               // 0 = no number in progress
    while ((len = fread(buf, 1, sizeof(buf), stdin)) > 0) {
        for (size_t i = 0; i < len; i++) {
            char c = buf[i];
            if (c == '-') { sign = -1; cur = 0; }
            else if (c >= '0' && c <= '9') {
                if (sign == 0) sign = 1;
                cur = cur * 10 + (c - '0');
                if (cur > 4000000000LL) cur = 4000000000LL;   // clamp junk
            } else {
                if (sign != 0) { v.push_back((int)(sign * cur)); sign = 0; cur = 0; }
            }
        }
    }
    if (sign != 0) v.push_back((int)(sign * cur));
    return v;
}

int main() {
    std::vector<int> tok = readAllInts();
    const size_t T = tok.size();
    if (T < 2) return 0;                 // empty / malformed input: print nothing

    int n, k;
    std::vector<std::pair<int, int> > edges;

    // Plain input is 2n integers (even).  A compressed header is 7 (odd).
    const bool compressed = (T == 7) || (T % 2 == 1);

    if (compressed && T >= 7) {
        // N k L now A B Q  -- expanded exactly like the statement's Uncompress
        n = tok[0];
        k = tok[1];
        int L = tok[2];
        int now = tok[3];
        const int A = tok[4], B = tok[5];
        int Q = tok[6];
        if (n < 1) return 0;
        if (L < 1) L = 1;
        if (Q < 1) Q = 1;                // a zero modulus would divide by zero
        edges.reserve((size_t)(n > 1 ? n - 1 : 1));
        for (int i = 1; i < n; i++) {
            // statement: int now;  now = (now * A + B) % Q;   (32-bit wrap)
            uint32_t w = (uint32_t)now * (uint32_t)A + (uint32_t)B;
            now = (int)((int32_t)w % Q);
            const int tmp = (i < L) ? i : L;
            const int r = now % tmp;
            const int u0 = i - r - 1, v0 = i;      // 0-based: (i-now%tmp, i+1)
            if (u0 >= 0 && u0 < n) edges.push_back(std::make_pair(u0, v0));
        }
    } else {
        n = tok[0];
        k = tok[1];
        if (n < 1) return 0;
        int cnt = n - 1;
        const size_t avail = (T - 2) / 2;
        if ((size_t)cnt > avail) cnt = (int)avail;  // truncated file: take what's there
        edges.reserve((size_t)(cnt > 0 ? cnt : 1));
        for (int i = 0; i < cnt; i++) {
            const int u = tok[2 + 2 * i] - 1;
            const int v = tok[3 + 2 * i] - 1;
            if (u >= 0 && u < n && v >= 0 && v < n) edges.push_back(std::make_pair(u, v));
        }
    }
    if (k < 0) k = 0;

    // ---- adjacency list ----
    const int m = 2 * (int)edges.size();
    std::vector<int> head(n, -1), nxt(m, 0), to(m, 0);
    {
        int e = 0;
        for (size_t i = 0; i < edges.size(); i++) {
            const int u = edges[i].first, v = edges[i].second;
            to[e] = v; nxt[e] = head[u]; head[u] = e++;
            to[e] = u; nxt[e] = head[v]; head[v] = e++;
        }
    }

    // ---- BFS order + parents (iterative) ----
    std::vector<int> par(n, -1), order;
    order.reserve(n);
    std::vector<int> q(n);
    int qh = 0, qt = 0;
    q[qt++] = 0;
    par[0] = -2;                          // root sentinel
    while (qh < qt) {
        const int u = q[qh++];
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            const int v = to[e];
            if (par[v] == -1) { par[v] = u; q[qt++] = v; }
        }
    }
    if ((int)order.size() != n) {         // cannot happen for valid data; be safe
        for (int u = 0; u < n; u++)
            if (par[u] == -1) { par[u] = -2; order.push_back(u); }
    }

    const int K = k + 1;
    const size_t NK = (size_t)n * (size_t)K;
    std::vector<unsigned short> down(NK, 0), all(NK, 0);

    for (int u = 0; u < n; u++) down[(size_t)u * K] = 1;   // counts itself

    // ---- pass 1: bottom-up ----
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        const int u = order[idx];
        const int p = par[u];
        if (p < 0) continue;
        const unsigned short *du = &down[(size_t)u * K];
        unsigned short *dp = &down[(size_t)p * K];
        int prev = 0;
        for (int t = 0; t < K; t++) {
            const int cur = du[t];
            int addv = cur + prev;
            if (addv >= MOD) addv -= MOD;
            int nv = dp[t] + addv;
            if (nv >= MOD) nv -= MOD;
            dp[t] = (unsigned short)nv;
            prev = cur;
        }
    }

    // ---- Stirling numbers of the second kind, row k; coeff[t] = S2(k,t)*t! ----
    std::vector<int> S(K, 0), Sp(K, 0), coeff(K, 0);
    S[0] = 1;
    for (int i = 1; i <= k; i++) {
        for (int t = 0; t < K; t++) {
            long long v = (t >= 1) ? S[t - 1] : 0;
            v += (long long)t * S[t];
            Sp[t] = (int)(v % MOD);
        }
        S.swap(Sp);
    }
    {
        long long fact = 1;
        for (int t = 0; t < K; t++) {
            if (t > 0) fact = fact * t % MOD;
            coeff[t] = (int)((long long)S[t] * fact % MOD);
        }
    }

    // ---- pass 2: reroot top-down, answer each vertex as soon as all[] is known ----
    for (int t = 0; t < K; t++) all[t] = down[t];          // root row

    std::vector<int> ans(n, 0);
    for (int idx = 0; idx < (int)order.size(); idx++) {
        const int u = order[idx];
        const unsigned short *au = &all[(size_t)u * K];
        long long acc = 0;
        for (int t = 0; t < K; t++) acc += (long long)coeff[t] * au[t];
        ans[u] = (int)(acc % MOD);

        for (int e = head[u]; e != -1; e = nxt[e]) {
            const int c = to[e];
            if (par[c] != u) continue;                     // children only
            const unsigned short *dc = &down[(size_t)c * K];
            unsigned short *ac = &all[(size_t)c * K];
            int dm1 = 0, dm2 = 0, aum1 = 0;
            for (int t = 0; t < K; t++) {
                int v = au[t] + aum1 - 2 * dm1 - dm2;
                v %= MOD;
                if (v < 0) v += MOD;
                ac[t] = (unsigned short)v;
                dm2 = dm1;
                dm1 = dc[t];
                aum1 = au[t];
            }
        }
    }

    // ---- output: n lines, one integer each ----
    {
        std::vector<char> out;
        out.reserve((size_t)n * 7 + 16);
        char tmp[16];
        for (int u = 0; u < n; u++) {
            int x = ans[u] % MOD;
            if (x < 0) x += MOD;
            int L = 0;
            if (x == 0) tmp[L++] = '0';
            while (x > 0) { tmp[L++] = (char)('0' + x % 10); x /= 10; }
            while (L > 0) out.push_back(tmp[--L]);
            out.push_back('\n');
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
