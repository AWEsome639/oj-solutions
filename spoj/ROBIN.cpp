// SPOJ ROBIN - Robintron
// Time-dependent Dijkstra (FIFO) over planets riding circular orbits.
// Jump i->j allowed when |P_i(t)-P_j(t)| <= r_j ; earliest such t' >= dist[i].
// C++14, fast fread input + buffered output.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
using namespace std;

typedef long double ld;

static const ld PI      = acosl(-1.0L);
static const ld TWO_PI  = 2.0L * PI;
static const ld INF     = 1e100L;
static const ld CEIL_EPS= 1e-9L;   // guard against rounding an exact integer up
static const ld TOL     = 1e-7L;   // geometric reachability tolerance
static const ld W_EPS   = 1e-18L;  // |w| below this == effectively static

// ---------- fast input ----------
static const char *inbuf;
static size_t inpos, inlen;

static inline int nextc() {
    return inpos < inlen ? (unsigned char)inbuf[inpos++] : -1;
}
static inline int peekc() {
    return inpos < inlen ? (unsigned char)inbuf[inpos] : -1;
}
static inline void skipws() {
    while (inpos < inlen && (unsigned char)inbuf[inpos] <= ' ') ++inpos;
}
static int readInt() {
    skipws();
    int c = nextc();
    bool neg = false;
    if (c == '-') { neg = true; c = nextc(); }
    else if (c == '+') c = nextc();
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = nextc(); }
    return neg ? -v : v;
}
static ld readFloat() {
    skipws();
    int c = nextc();
    bool neg = false;
    if (c == '-') { neg = true; c = nextc(); }
    else if (c == '+') c = nextc();
    ld v = 0.0L;
    while (c >= '0' && c <= '9') { v = v * 10.0L + (ld)(c - '0'); c = nextc(); }
    if (c == '.') {
        c = nextc();
        ld p = 0.1L;
        while (c >= '0' && c <= '9') { v += (ld)(c - '0') * p; p *= 0.1L; c = nextc(); }
    }
    if (c == 'e' || c == 'E') {
        c = nextc();
        bool eneg = false;
        if (c == '-') { eneg = true; c = nextc(); }
        else if (c == '+') c = nextc();
        int e = 0;
        while (c >= '0' && c <= '9') { e = e * 10 + (c - '0'); c = nextc(); }
        v *= powl(10.0L, (ld)(eneg ? -e : e));
    }
    return neg ? -v : v;
}

// ---------- output ----------
static string outbuf;
static void writeLL(long long x) {
    if (x < 0) { outbuf.push_back('-'); x = -x; }
    char tmp[32];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    while (x > 0) { tmp[n++] = char('0' + x % 10); x /= 10; }
    while (n > 0) outbuf.push_back(tmp[--n]);
    outbuf.push_back('\n');
}

// earliest t' >= t with planet i (riding) inside planet j's gravity well
static inline ld nextJump(ld Ri, ld phii, ld si,
                          ld Rj, ld phij, ld sj, ld rj, ld t) {
    if (Ri == 0.0L || Rj == 0.0L) {
        ld d = Ri > Rj ? Ri : Rj;          // constant distance
        return (d <= rj + TOL) ? t : INF;
    }
    if (rj >= Ri + Rj) return t;           // always inside well
    ld dmin = fabsl(Ri - Rj);
    if (dmin > rj + TOL) return INF;       // never reachable
    ld K = (rj * rj - dmin * dmin) / (4.0L * Ri * Rj);
    if (K < 0.0L) K = 0.0L;
    if (K > 1.0L) K = 1.0L;
    ld alpha = 2.0L * asinl(sqrtl(K));     // window |Delta| <= alpha
    ld w = sj - si;
    ld delta = remainderl(phij - phii + w * t, TWO_PI);
    if (fabsl(delta) <= alpha) return t;
    if (fabsl(w) < W_EPS) return INF;      // static & outside window
    ld dt;
    if (w > 0.0L) {
        if (delta > alpha) dt = (TWO_PI - alpha - delta) / w;
        else               dt = (-alpha - delta) / w;
    } else {
        ld v = -w;
        if (delta > alpha) dt = (delta - alpha) / v;
        else               dt = (delta + TWO_PI - alpha) / v;
    }
    if (dt < 0.0L) dt = 0.0L;
    return t + dt;
}

int main() {
    // read all stdin
    string data;
    {
        char buf[1 << 16];
        size_t k;
        while ((k = fread(buf, 1, sizeof buf, stdin)) > 0) data.append(buf, k);
    }
    inbuf = data.data();
    inlen = data.size();
    inpos = 0;
    outbuf.reserve(1 << 16);

    if (inlen == 0) return 0;
    int n = readInt();
    vector<ld> R, phi, r, s, dist;
    vector<char> used;
    for (int tc = 0; tc < n; ++tc) {
        int m = readInt();
        R.resize(m); phi.resize(m); r.resize(m); s.resize(m);
        for (int i = 0; i < m; ++i) {
            ld x = readFloat(), y = readFloat();
            r[i] = readFloat(); s[i] = readFloat();
            R[i] = hypotl(x, y);
            phi[i] = atan2l(y, x);
        }
        if (m == 1) { writeLL(0); continue; }

        dist.assign(m, INF);
        used.assign(m, 0);
        dist[0] = 0.0L;
        for (int iter = 0; iter < m; ++iter) {
            int i = -1;
            ld best = INF;
            for (int k = 0; k < m; ++k)
                if (!used[k] && dist[k] < best) { best = dist[k]; i = k; }
            if (i < 0) break;
            used[i] = 1;
            if (i == m - 1) break;         // destination finalized
            ld t = dist[i];
            ld Ri = R[i], phii = phi[i], si = s[i];
            for (int j = 0; j < m; ++j) {
                if (used[j] || j == i) continue;
                ld nt = nextJump(Ri, phii, si, R[j], phi[j], s[j], r[j], t);
                if (nt < dist[j]) dist[j] = nt;
            }
        }
        ld ans = dist[m - 1];
        long long days;
        if (ans >= INF * 0.5L) days = 0;   // unreachable (guaranteed not to happen)
        else {
            days = (long long)ceill(ans - CEIL_EPS);
            if (days < 0) days = 0;
        }
        writeLL(days);
    }
    fwrite(outbuf.data(), 1, outbuf.size(), stdout);
    return 0;
}