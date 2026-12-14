#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int n, q;
vector<int> spf;
vector<set<int>> S;
vector<int> nxt;
vector<char> active;

vector<int> factors(int x) {
    vector<int> res;
    while (x > 1) {
        int p = spf[x];
        res.push_back(p);
        while (x % p == 0) x /= p;
    }
    return res;
}

int calc_nxt(int x) {
    int ans = INF;
    for (int p : factors(x)) {
        auto &s = S[p];
        auto it = s.find(x);
        auto nx = next(it);
        if (nx != s.end()) ans = min(ans, *nx);
    }
    return ans;
}

// segment tree range minimum
vector<int> seg;
int N2;
void seg_update(int pos, int val) {
    int p = pos + N2;
    seg[p] = val;
    for (p >>= 1; p; p >>= 1) seg[p] = min(seg[p << 1], seg[p << 1 | 1]);
}
int seg_query(int l, int r) {
    int ans = INF;
    for (l += N2, r += N2; l <= r; l >>= 1, r >>= 1) {
        if (l & 1) ans = min(ans, seg[l++]);
        if (!(r & 1)) ans = min(ans, seg[r--]);
    }
    return ans;
}

int main() {
    scanf("%d %d", &n, &q);
    spf.assign(n + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (!spf[i]) { spf[i] = i; primes.push_back(i); }
        for (int p : primes) {
            if (p > spf[i] || 1LL * i * p > n) break;
            spf[i * p] = p;
        }
    }
    S.resize(n + 1);
    nxt.assign(n + 1, INF);
    active.assign(n + 1, 0);
    N2 = 1; while (N2 < n + 1) N2 <<= 1;
    seg.assign(2 * N2, INF);

    char op[4];
    while (q--) {
        scanf("%s", op);
        if (op[0] == 'S') {
            int x;
            scanf("%d", &x);
            if (!active[x]) {
                active[x] = 1;
                auto f = factors(x);
                for (int p : f) S[p].insert(x);
                for (int p : f) {
                    auto &s = S[p];
                    auto it = s.find(x);
                    if (it != s.begin()) {
                        int y = *prev(it);
                        nxt[y] = calc_nxt(y);
                        seg_update(y, nxt[y]);
                    }
                }
                nxt[x] = calc_nxt(x);
                seg_update(x, nxt[x]);
            } else {
                active[x] = 0;
                auto f = factors(x);
                for (int p : f) {
                    auto &s = S[p];
                    auto it = s.find(x);
                    if (it != s.begin()) {
                        int y = *prev(it);
                        s.erase(it);
                        nxt[y] = calc_nxt(y);
                        seg_update(y, nxt[y]);
                    } else {
                        s.erase(it);
                    }
                }
                nxt[x] = INF;
                seg_update(x, INF);
            }
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            int m = seg_query(l, r);
            printf(m <= r ? "DA\n" : "NE\n");
        }
    }
    return 0;
}
// Time: O((n+q) log n * omega(x)), Memory: O(n + q*omega(x))
