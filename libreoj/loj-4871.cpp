#include <bits/stdc++.h>
#include <array>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

// terminal digit of the digit-multiplication game starting from x
static inline int terminal(ull x) {
    while (x >= 10) {
        ull y = 1;
        while (x) { y *= x % 10; x /= 10; }
        x = y;
    }
    return (int)x;
}

// exponent increments of each digit 1..9 in 2^a * 3^b * 5^c * 7^d
static const int DA[10] = {0, 0, 1, 0, 2, 0, 1, 0, 3, 0};
static const int DB[10] = {0, 0, 0, 1, 0, 0, 1, 0, 0, 2};
static const int DC[10] = {0, 0, 0, 0, 0, 1, 0, 0, 0, 0};
static const int DD[10] = {0, 0, 0, 0, 0, 0, 0, 1, 0, 0};

static ll pw10[19];

// state key: (len, a, b, c, d).  len <= 19, a <= 57, b <= 38, c,d <= 19.
static inline ull stateKey(int len, int a, int b, int c, int d) {
    return (((((ull)len << 6) | (ull)a) << 6 | (ull)b) << 5 | (ull)c) << 5 | (ull)d;
}

// memo is SHARED by all queries: T(len, a,b,c,d) depends only on the state,
// not on the query n.
static unordered_map<ull, array<ll, 10> > memo;

// T(len, P): counts of terminal digits over all 10^len suffixes appended
// to a prefix whose digit product is P = 2^a 3^b 5^c 7^d (P > 0).
static array<ll, 10> T(int len, int a, int b, int c, int d) {
    ull key = stateKey(len, a, b, c, d);
    unordered_map<ull, array<ll, 10> >::const_iterator it = memo.find(key);
    if (it != memo.end()) return it->second;

    array<ll, 10> res;
    res.fill(0);
    if (len == 0) {
        ull val = 1;
        for (int i = 0; i < a; i++) val *= 2ULL;
        for (int i = 0; i < b; i++) val *= 3ULL;
        for (int i = 0; i < c; i++) val *= 5ULL;
        for (int i = 0; i < d; i++) val *= 7ULL;
        res[terminal(val)] = 1;
    } else {
        // appended suffix starts with digit 0 -> product becomes 0 -> terminal 0
        res[0] += pw10[len - 1];
        for (int dig = 1; dig <= 9; dig++) {
            array<ll, 10> r = T(len - 1, a + DA[dig], b + DB[dig],
                                 c + DC[dig], d + DD[dig]);
            for (int t = 0; t < 10; t++) res[t] += r[t];
        }
    }
    memo.insert(make_pair(key, res));
    return res;
}

static void addTo(array<ll, 10>& a, const array<ll, 10>& b) {
    for (int t = 0; t < 10; t++) a[t] += b[t];
}

static array<ll, 10> solve(ull n) {
    string s = to_string(n);
    int L = (int)s.size();

    // all positive integers with fewer than L digits
    static ll shortCacheAns[20][10];
    static bool shortReady[20];
    if (!shortReady[L]) {
        array<ll, 10> cur;
        cur.fill(0);
        if (L - 1 >= 1) {
            // reconstruct from scratch for this L (cheap, L <= 19)
            for (int k = 1; k < L; k++) {
                for (int dig = 1; dig <= 9; dig++) {
                    array<ll, 10> r = T(k - 1, DA[dig], DB[dig], DC[dig], DD[dig]);
                    addTo(cur, r);
                }
            }
        }
        for (int t = 0; t < 10; t++) shortCacheAns[L][t] = cur[t];
        shortReady[L] = true;
    }
    array<ll, 10> ans;
    for (int t = 0; t < 10; t++) ans[t] = shortCacheAns[L][t];

    // numbers with exactly L digits and <= n
    int a = 0, b = 0, c = 0, d = 0;
    bool hasZero = false;
    for (int i = 0; i < L; i++) {
        int cur = s[i] - '0';
        int lo = (i == 0) ? 1 : 0;
        for (int dig = lo; dig < cur; dig++) {
            if (dig == 0) {
                ans[0] += pw10[L - 1 - i];
            } else {
                array<ll, 10> r = T(L - 1 - i, a + DA[dig], b + DB[dig],
                                     c + DC[dig], d + DD[dig]);
                addTo(ans, r);
            }
        }
        if (cur == 0) {
            // tight prefix now contains a zero: every number sharing this
            // prefix and not exceeding n (i.e. suffix <= n's suffix) ends at 0
            hasZero = true;
            ull suffix = n % (ull)pw10[L - 1 - i];
            ans[0] += (ll)suffix + 1;
            break;
        }
        a += DA[cur]; b += DB[cur]; c += DC[cur]; d += DD[cur];
    }
    if (!hasZero) {
        array<ll, 10> r = T(0, a, b, c, d);
        addTo(ans, r); // n itself
    }
    return ans;
}

int main() {
    pw10[0] = 1;
    for (int i = 1; i <= 18; i++) pw10[i] = pw10[i - 1] * 10LL;
    memo.reserve(300000);
    memo.max_load_factor(0.7f);

    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        ull n;
        if (scanf("%llu", &n) != 1) break;
        array<ll, 10> ans = solve(n);
        for (int i = 0; i < 10; i++) {
            printf("%lld%c", ans[i], i == 9 ? '\n' : ' ');
        }
    }
    return 0;
}
