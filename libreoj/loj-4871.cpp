#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

static int terminal(ull x) {
    while (x >= 10) {
        ull y = 1;
        while (x) { y *= x % 10; x /= 10; }
        x = y;
    }
    return (int)x;
}

struct Key {
    int pos;
    int started;
    ull prod;
    bool operator<(const Key& o) const {
        if (pos != o.pos) return pos < o.pos;
        if (started != o.started) return started < o.started;
        return prod < o.prod;
    }
};

static string S;
static int L;
static map<Key, array<ll, 10> > memo;

static array<ll, 10> dfs(int pos, bool tight, bool started, ull prod) {
    array<ll, 10> res;
    res.fill(0);
    if (pos == L) {
        if (started) res[terminal(prod)] = 1;
        return res;
    }
    if (!tight) {
        Key k{pos, started ? 1 : 0, prod};
        auto it = memo.find(k);
        if (it != memo.end()) return it->second;
    }
    int lim = tight ? (S[pos] - '0') : 9;
    for (int d = 0; d <= lim; d++) {
        bool nt = tight && (d == lim);
        array<ll, 10> r;
        if (!started) {
            if (d == 0) {
                r = dfs(pos + 1, nt, false, 1);
            } else {
                r = dfs(pos + 1, nt, true, (ull)d);
            }
        } else {
            if (d == 0) {
                r = dfs(pos + 1, nt, true, prod);
                ll total = 0;
                for (int i = 0; i < 10; i++) total += r[i];
                r.fill(0);
                r[0] = total;
            } else {
                r = dfs(pos + 1, nt, true, prod * (ull)d);
            }
        }
        for (int i = 0; i < 10; i++) res[i] += r[i];
    }
    if (!tight) {
        Key k{pos, started ? 1 : 0, prod};
        memo[k] = res;
    }
    return res;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ull n;
        scanf("%llu", &n);
        S = to_string(n);
        L = (int)S.size();
        memo.clear();
        array<ll, 10> ans = dfs(0, true, false, 1);
        for (int i = 0; i < 10; i++) {
            printf("%lld%c", ans[i], i + 1 == 10 ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O(L * P * 10), Memory: O(L * P)
