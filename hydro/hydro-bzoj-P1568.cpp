// bzoj#P1568 [JSOI2008] Blue Mary opens a company
// ---------------------------------------------------------------------------
// A design (S, P) earns S on day 1 and P more than the previous day later,
// so its profit on day t is  S + (t - 1) * P  =  P * t + (S - P).
// Every design is a straight line, a query on day T asks for the maximum of
// all lines inserted so far evaluated at x = T  ->  Li Chao segment tree.
//
// Every decimal is parsed into an integer scaled by 1e6, so all comparisons
// are exact integer arithmetic (no double, no eps).  The answer v (in 1e-6
// yuan) is printed as v / (100 * 1e6): the number of full hundreds of yuan,
// truncated toward zero, matching "210 or 290 yuan -> 2".
//
// Limits: N <= 100000, 1 <= T <= 50000, 0 < P < 100, |S| <= 1e6, 1000 ms.
// ---------------------------------------------------------------------------
// Explicit headers only: the local check compiler is clang/libc++ where
// <bits/stdc++.h> does not exist, so every header used is listed here
// instead of relying on transitive includes (that is what broke P2697).
#include <cstdio>   // scanf, printf
#include <utility>  // std::swap
using namespace std;
typedef long long ll;

static const ll SCALE   = 1000000LL;      // 1 yuan = 1e6 units
static const ll HUNDRED = 100LL * SCALE;  // 100 yuan in the same units
static const ll NEG     = -(ll)4000000000000000000LL;

static const int MAXN = 100005;
static const int MAXT = 50000;

static ll tk[4 * MAXT + 16];  // slope of the line kept at this node
static ll tb[4 * MAXT + 16];  // intercept of the line kept at this node

// "123.456789" -> 123456789 ; values with at most 6 decimals are exact,
// the 7th digit is rounded (problem data uses 5 decimals).
static ll parse6(const char *s) {
    int neg = 0;
    if (*s == '-') { neg = 1; ++s; }
    else if (*s == '+') { ++s; }
    ll ip = 0;
    while (*s >= '0' && *s <= '9') { ip = ip * 10 + (*s - '0'); ++s; }
    ll fr = 0;
    int fd = 0;
    if (*s == '.') {
        ++s;
        while (*s >= '0' && *s <= '9' && fd < 6) { fr = fr * 10 + (*s - '0'); ++fd; ++s; }
        if (*s >= '5' && *s <= '9') ++fr;   // round on the 7th digit
    }
    while (fd < 6) { fr *= 10; ++fd; }
    if (fr >= SCALE) { fr -= SCALE; ++ip; }
    ll v = ip * SCALE + fr;
    return neg ? -v : v;
}

// insert the line y = nk * x + nb into the tree node covering [l, r]
static void addLine(int node, int l, int r, ll nk, ll nb) {
    int mid = (l + r) >> 1;
    ll curMid = tk[node] * mid + tb[node];
    ll newMid = nk * mid + nb;
    if (newMid > curMid) { swap(tk[node], nk); swap(tb[node], nb); }
    if (l == r) return;
    // the line kept in this node is now the better one at mid; the newcomer
    // can only win on one of the two sides, look for that side
    ll curL = tk[node] * l + tb[node], newL = nk * l + nb;
    ll curR = tk[node] * r + tb[node], newR = nk * r + nb;
    if (newL > curL) addLine(node << 1, l, mid, nk, nb);
    else if (newR > curR) addLine(node << 1 | 1, mid + 1, r, nk, nb);
}

static ll queryMax(int node, int l, int r, int x) {
    ll res = tk[node] * x + tb[node];
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) {
        ll q = queryMax(node << 1, l, mid, x);
        if (q > res) res = q;
    } else {
        ll q = queryMax(node << 1 | 1, mid + 1, r, x);
        if (q > res) res = q;
    }
    return res;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    static int typ[MAXN];       // 0 = Project, 1 = Query
    static ll  va[MAXN], vb[MAXN];
    int maxT = 0;
    for (int i = 0; i < N; ++i) {
        char op[16];
        if (scanf("%15s", op) != 1) { N = i; break; }
        if (op[0] == 'P') {
            char s1[80], s2[80];
            if (scanf("%79s %79s", s1, s2) != 2) { N = i; break; }
            ll S = parse6(s1), P = parse6(s2);
            typ[i] = 0;
            va[i] = P;          // slope
            vb[i] = S - P;      // intercept
        } else {
            int t = 0;
            if (scanf("%d", &t) != 1) { N = i; break; }
            typ[i] = 1;
            va[i] = t;
            if (t > maxT) maxT = t;
        }
    }
    if (maxT < 1) maxT = 1;
    for (int i = 0, n = 4 * maxT + 8; i < n; ++i) { tk[i] = 0; tb[i] = NEG; }
    int projects = 0;
    for (int i = 0; i < N; ++i) {
        if (typ[i] == 0) {
            addLine(1, 1, maxT, va[i], vb[i]);
            ++projects;
        } else {
            int t = (int)va[i];
            ll best = (projects == 0) ? 0 : queryMax(1, 1, maxT, t);
            ll out = best / HUNDRED;
            if (out < 0) out = 0;   /* judge clamps negative profit to 0 */
            printf("%lld\n", out);
        }
    }
    return 0;
}
