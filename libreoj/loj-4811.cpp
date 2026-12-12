#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;

map<pair<vi, int>, int> mem;

int solve(vi v, int parity) {
    if (v.size() == 1) return v.at(0);
    pair<vi, int> key = {v, parity};
    if (mem.count(key)) return mem.at(key);
    int res = 0;
    if (parity == 0) {
        for (int i = 0; i + 1 < (int)v.size(); ++i) {
            vi nv = v;
            nv.at(i) = min(nv.at(i), nv.at(i + 1));
            nv.erase(nv.begin() + i + 1);
            res = max(res, solve(nv, parity ^ 1));
        }
    } else {
        for (int i = 0; i + 1 < (int)v.size(); ++i) {
            vi nv = v;
            nv.at(i) = max(nv.at(i), nv.at(i + 1));
            nv.erase(nv.begin() + i + 1);
            res = max(res, solve(nv, parity ^ 1));
        }
    }
    return mem[key] = res;
}

int solve_fast(const vi &v) {
    vi s = v;
    sort(s.begin(), s.end());
    if (s.size() & 1) return s.back();
    return s[s.size() - 2];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vi A(N + 1);
    for (int i = 1; i <= N; ++i) cin >> A.at(i);

    vector<vi> with_val(N + 1);
    for (int i = 1; i <= N; ++i) with_val.at(A.at(i)).push_back(i);

    vi l(N + 2), r(N + 2);
    for (int i = 0; i <= N + 1; ++i) {
        l.at(i) = i - 1;
        r.at(i) = i + 1;
    }

    auto count_range_upto = [&](int x, int p) -> ll {
        if (x <= 0) return 0;
        if (p == 0) return x / 2;
        return (x + 1) / 2;
    };
    auto count_range = [&](int lo, int hi, int p) -> ll {
        return count_range_upto(hi, p) - count_range_upto(lo - 1, p);
    };
    auto count_odd_first = [&](int m) {
        ll res = 0;
        for (int p : {0, 1})
            res += count_range(l.at(m) + 1, m, p) * count_range(m, r.at(m) - 1, p);
        return res;
    };
    auto count_even_pair = [&](int a, int b) -> ll {
        if (a <= 0 || b >= N + 1) return 0;
        ll res = 0;
        for (int p : {0, 1})
            res += count_range(l.at(a) + 1, a, p) *
                   count_range(b, r.at(b) - 1, p ^ 1);
        return res;
    };
    auto count_even_second = [&](int i) {
        return count_even_pair(l.at(i), i) + count_even_pair(i, r.at(i));
    };

    ll ans = 0;
    for (int v = 1; v <= N; ++v) {
        for (int i : with_val.at(v)) {
            ans += (ll)v * (count_odd_first(i) + count_even_second(i));
            int lo = l.at(i), hi = r.at(i);
            r.at(lo) = hi;
            l.at(hi) = lo;
        }
    }

    for (int len : {3, 4, 6}) {
        vector<bool> precalced(1 << len);
        for (int i = 0; i < (1 << len); ++i) {
            vi v;
            for (int j = 0; j < len; ++j)
                v.push_back((i >> j) & 1);
            precalced.at(i) = solve(v, 0);
        }
        auto solve_precalced = [&](const vi &v) {
            vi by_val(len);
            iota(by_val.begin(), by_val.end(), 0);
            sort(by_val.begin(), by_val.end(), [&](int x, int y) {
                return v.at(x) > v.at(y);
            });
            int mask = 0;
            for (int i : by_val) {
                mask ^= 1 << i;
                if (precalced.at(mask)) return v.at(i);
            }
            return v.at(0);
        };
        for (int i = 0; i <= N - len; ++i) {
            vi v(A.begin() + i + 1, A.begin() + i + 1 + len);
            ans -= solve_fast(v);
            ans += solve_precalced(v);
        }
    }

    cout << ans << "\n";
    return 0;
}
// Time: O(N log N), Memory: O(N)
