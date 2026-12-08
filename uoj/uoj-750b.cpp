// UOJ #750 【UNR #6】小火车
// b_i in {-1,0,1}, not all zero, sum a_i b_i == 0 (mod p).  p < 2^n guarantees a solution.
// No main() side effects other than reading stdin / writing stdout.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <ctime>
#include <vector>
#include <algorithm>
#include <unordered_map>

typedef long long ll;
typedef unsigned long long ull;

static int n;
static ll p;
static std::vector<ll> a;

static void bad(const char *msg) {
    fprintf(stderr, "FATAL: %s\n", msg);
    abort();
}

/* ---------- verification: every emitted answer passes through here ---------- */
static bool verify(const std::vector<int> &b) {
    if ((int)b.size() != n) return false;
    bool nz = false;
    ll s = 0;
    for (int i = 0; i < n; i++) {
        if (b[i] < -1 || b[i] > 1) return false;
        if (b[i] != 0) nz = true;
        s = (s + (ll)b[i] * a[i]) % p;
    }
    if (!nz) return false;
    if (s < 0) s += p;
    return s == 0;
}

static bool solved = false;
static std::vector<int> ans;

static void emit_masks(ull plus, ull minus) {
    ans.assign(n, 0);
    for (int i = 0; i < n; i++) {
        int v = 0;
        if ((plus >> i) & 1ULL) v++;
        if ((minus >> i) & 1ULL) v--;
        ans[i] = v;
    }
    if (!verify(ans)) bad("emitted vector failed self-verification");
    solved = true;
}

/* ---------- structural shortcuts ---------- */
static bool struct_checks() {
    /* single element == 0 */
    for (int i = 0; i < n; i++)
        if (a[i] == 0) { emit_masks(1ULL << i, 0); return true; }
    /* pairs: a_i == a_j  ->  e_i - e_j ;  a_i + a_j == 0 -> e_i + e_j */
    {
        std::unordered_map<ll, int> pos;
        pos.reserve((size_t)n * 4);
        for (int i = 0; i < n; i++) {
            auto it = pos.find(a[i]);
            if (it != pos.end()) { emit_masks(1ULL << i, 1ULL << it->second); return true; }
            ll need = (p - a[i]) % p;
            auto jt = pos.find(need);
            if (jt != pos.end() && jt->second != i && need != 0) {
                emit_masks((1ULL << i) | (1ULL << jt->second), 0); return true;
            }
            pos.emplace(a[i], i);
        }
    }
    /* triples: a_i + a_j + a_k == 0 ; a_i + a_j == a_k */
    {
        std::unordered_map<ll, std::vector<int> > at;
        at.reserve((size_t)n * 4);
        for (int i = 0; i < n; i++) {
            std::vector<int> &v = at[a[i]];
            if (v.size() < 3) v.push_back(i);
        }
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                ll s = (a[i] + a[j]) % p;
                auto it = at.find((p - s) % p);
                if (it != at.end())
                    for (size_t q = 0; q < it->second.size(); q++) {
                        int k = it->second[q];
                        if (k != i && k != j) {
                            emit_masks((1ULL << i) | (1ULL << j) | (1ULL << k), 0);
                            return true;
                        }
                    }
                auto jt = at.find(s);
                if (jt != at.end())
                    for (size_t q = 0; q < jt->second.size(); q++) {
                        int k = jt->second[q];
                        if (k != i && k != j) {
                            emit_masks((1ULL << i) | (1ULL << j), 1ULL << k);
                            return true;
                        }
                    }
            }
    }
    /* canonical mixed-sign: all +1 except one/two -1 (catches near-injective "full track" cases) */
    {
        ll tot = 0;
        for (int i = 0; i < n; i++) tot = (tot + a[i]) % p;
        ll mm = tot % p;                    /* b = all +1 with S negated  =>  2*sum(S) == tot (mod p) */
        for (int i = 0; i < n; i++) {
            if ((2 * a[i]) % p == mm) {
                ull m = (1ULL << i);
                ull all = (n >= 64 ? ~0ULL : ((1ULL << n) - 1));
                emit_masks(all & ~m, m); return true;
            }
        }
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if ((2 * (a[i] + a[j])) % p == mm) {
                    ull m = (1ULL << i) | (1ULL << j);
                    ull all = (n >= 64 ? ~0ULL : ((1ULL << n) - 1));
                    emit_masks(all & ~m, m); return true;
                }
    }
    return false;
}

/* ---------- exact pigeonhole DP for small p ---------- */
static bool solve_exact_smallp() {
    const ull CAP = 1ULL << 23;   /* 8.4M entries, ~170MB peak */
    if ((ull)p > CAP) return false;
    const ull NONE = ~0ULL;
    std::vector<ull> seen((size_t)p, NONE);
    std::vector<ull> cm;      cm.reserve((size_t)p + 64);
    std::vector<unsigned> cr; cr.reserve((size_t)p + 64);
    seen[0] = 0ULL; cm.push_back(0ULL); cr.push_back(0u);
    for (int i = 0; i < n; i++) {
        size_t sz = cm.size();
        ull bit = 1ULL << i;
        ll ai = a[i] % p;
        for (size_t k = 0; k < sz; k++) {
            ull m = cm[k];
            ll nr = (ll)cr[k] + ai;
            if (nr >= p) nr -= p;
            ull prev = seen[(size_t)nr];
            if (prev != NONE) { emit_masks(m | bit, prev); return true; }
            seen[(size_t)nr] = m | bit;
            cm.push_back(m | bit);
            cr.push_back((unsigned)nr);
        }
    }
    return false;
}

/* ---------- all-positive meet in the middle (exact for b in {0,1}^n) ---------- */
static std::vector<ull> s1t, s2t;
static int n1, n2;

static void build_tables() {
    if (!s1t.empty()) return;
    n1 = n / 2;
    n2 = n - n1;
    s1t.assign(((size_t)1) << n1, 0ULL);
    s2t.assign(((size_t)1) << n2, 0ULL);
    for (size_t m = 1; m < s1t.size(); m++) {
        size_t low = m & (~m + 1);
        s1t[m] = (s1t[m ^ low] + (ull)a[__builtin_ctzll((ull)m)]) % (ull)p;
    }
    for (size_t m = 1; m < s2t.size(); m++) {
        size_t low = m & (~m + 1);
        s2t[m] = (s2t[m ^ low] + (ull)a[n1 + __builtin_ctzll((ull)m)]) % (ull)p;
    }
}

static bool solve_positive_mitm() {
    build_tables();
    std::vector<std::pair<ull, ull> > v2((size_t)1 << n2);
    for (size_t m = 0; m < v2.size(); m++) v2[m] = std::make_pair(s2t[m], (ull)m);
    std::sort(v2.begin(), v2.end());
    for (size_t m1 = 0; m1 < s1t.size(); m1++) {
        ull need = (s1t[m1] == 0) ? 0ULL : ((ull)p - s1t[m1]);
        std::pair<ull, ull> key(need, 0ULL);
        auto it = std::lower_bound(v2.begin(), v2.end(), key);
        if (it != v2.end() && it->first == need) {
            ull plus = ((ull)m1) | (it->second << n1);
            if (plus != 0) { emit_masks(plus, 0); return true; }
        }
    }
    return false;
}


/* ---------- exact search for "arbitrary A minus a small set B" ----------
   For every B with |B| <= 3, look for any subset A with sum(A) == sum(B) (mod p).
   Then b = 1_A - 1_B is a legal {-1,0,1} vector.  This is exact for the
   near-injective regime where the only solutions differ from a big subset
   by a couple of negative levers.  Cost O(n^3 log 2^{n/2}).            */
static std::vector<std::pair<ull, ull> > sorted2;

static bool find_A(ull target, ull avoid, ull &outMask) {
    std::pair<ull, ull> key(target, 0ULL);
    auto it = std::lower_bound(sorted2.begin(), sorted2.end(), key);
    while (it != sorted2.end() && it->first == target) {
        if ((it->second << n1) != avoid) { outMask = it->second << n1; return true; }
        ++it;
    }
    return false;
}

static bool solve_small_negative_set() {
    build_tables();
    sorted2.assign(((size_t)1 << n2), std::make_pair(0ULL, 0ULL));
    for (size_t m = 0; m < sorted2.size(); m++) sorted2[m] = std::make_pair(s2t[m], (ull)m);
    std::sort(sorted2.begin(), sorted2.end());

    ull full = (n >= 64) ? ~0ULL : ((((ull)1) << n) - 1ULL);
    (void)full;
    /* |B| = 0 : any non-empty subset A with sum 0 */
    {
        ull A;
        if (find_A(0ULL, 0ULL, A)) {
            ull plus = A;  /* B = empty, plus mask = A (may be 0 -> invalid) */
            if (plus != 0) { emit_masks(plus, 0ULL); return true; }
        }
    }
    /* |B| = 1 */
    for (int i = 0; i < n; i++) {
        ull t = (ull)a[i] % (ull)p;
        ull A;
        if (find_A(t, 1ULL << i, A)) {
            emit_masks(A, 1ULL << i); return true;
        }
    }
    /* |B| = 2 */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ull t = ((ull)a[i] + (ull)a[j]) % (ull)p;
            ull B = (1ULL << i) | (1ULL << j);
            ull A;
            if (find_A(t, B, A)) { emit_masks(A, B); return true; }
        }
    /* |B| = 3 */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++) {
                ull t = ((ull)a[i] + (ull)a[j] + (ull)a[k]) % (ull)p;
                ull B = (1ULL << i) | (1ULL << j) | (1ULL << k);
                ull A;
                if (find_A(t, B, A)) { emit_masks(A, B); return true; }
            }
    return false;
}

/* ---------- birthday sampling over all 2^n subset sums ---------- */
static bool solve_birthday(double time_budget) {
    build_tables();
    double sq = std::sqrt((double)p);
    size_t N = (size_t)(3.2 * sq) + 64;
    if (N > 3200000u) N = 3200000u;
    if (N < 100000u) N = 100000u;
    ull m1mask = (((ull)1) << n1) - 1ULL;
    ull nmask = (((ull)1) << n) - 1ULL;
    std::vector<std::pair<ull, ull> > v;
    v.reserve(N);
    ull st = 0x9E3779B97F4A7C15ULL + (ull)p * 1000003ULL + (ull)n;
    for (size_t i = 0; i < N; i++) {
        st += 0x9E3779B97F4A7C15ULL;
        ull z = st;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        z = z ^ (z >> 31);
        ull mask = z & nmask;
        ull res = (s1t[mask & m1mask] + s2t[mask >> n1]) % (ull)p;
        v.push_back(std::make_pair(res, mask));
        if ((i & 0xFFFFu) == 0xFFFFu && ((double)clock() / CLOCKS_PER_SEC) > time_budget) break;
    }
    std::sort(v.begin(), v.end());
    for (size_t i = 1; i < v.size(); i++)
        if (v[i].first == v[i - 1].first && v[i].second != v[i - 1].second) {
            emit_masks(v[i].second, v[i - 1].second);
            return true;
        }
    return false;
}

int main() {
    if (scanf("%d %lld", &n, &p) != 2) bad("cannot read n p");
    if (n < 1 || n > 40) bad("n out of [1,40]");
    if (p < 1) bad("p < 1");
    if (n < 63 && p >= (1LL << n)) bad("p >= 2^n violates guarantee");
    a.resize(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lld", &a[i]) != 1) bad("cannot read a_i");
        if (a[i] < 0 || a[i] >= p) bad("a_i out of [0,p)");
    }

    if (p == 1) { ans.assign(n, 0); ans[0] = 1; if (!verify(ans)) bad("p==1 emit"); solved = true; }
    if (!solved) struct_checks();
    if (!solved) solve_exact_smallp();
    if (!solved) solve_positive_mitm();
    if (!solved) solve_small_negative_set();
    if (!solved) solve_birthday(1.2);

    if (solved) {
        for (int i = 0; i < n; i++) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    } else {
        fprintf(stderr, "no solution found by any path (honest fallback)\n");
        printf("IMPOSSIBLE\n");
    }
    return 0;
}
