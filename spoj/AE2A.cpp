#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> a;

    BigInt(uint64_t x = 0) {
        if (x == 0) {
            a.push_back(0);
        } else {
            while (x > 0) {
                a.push_back((uint32_t)(x % BASE));
                x /= BASE;
            }
        }
    }

    void trim() {
        while (a.size() > 1 && a.back() == 0) a.pop_back();
    }

    void mulSmall(uint64_t v) {
        if (v == 0) {
            a.assign(1, 0);
            return;
        }
        uint64_t carry = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            uint64_t cur = (uint64_t)a[i] * v + carry;
            a[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) {
            a.push_back((uint32_t)(carry % BASE));
            carry /= BASE;
        }
        trim();
    }

    void divSmall(uint64_t v) {
        uint64_t rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            uint64_t cur = rem * BASE + a[i];
            a[i] = (uint32_t)(cur / v);
            rem = cur % v;
        }
        trim();
    }

    void add(const BigInt &o) {
        if (a.size() < o.a.size()) a.resize(o.a.size(), 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            uint64_t sum = (uint64_t)a[i] + (i < o.a.size() ? o.a[i] : 0) + carry;
            a[i] = (uint32_t)(sum % BASE);
            carry = sum / BASE;
        }
        if (carry) a.push_back((uint32_t)carry);
        trim();
    }

    void sub(const BigInt &o) {
        // Assumes *this >= o.
        int64_t borrow = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            int64_t cur = (int64_t)a[i] - (i < o.a.size() ? (int64_t)o.a[i] : 0) - borrow;
            if (cur < 0) {
                cur += (int64_t)BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            a[i] = (uint32_t)cur;
        }
        trim();
    }

    int cmp(const BigInt &o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        }
        return 0;
    }

    BigInt multiply(const BigInt &o) const {
        vector<uint64_t> res(a.size() + o.a.size() + 3, 0);
        for (size_t i = 0; i < a.size(); ++i) {
            uint64_t carry = 0;
            for (size_t j = 0; j < o.a.size(); ++j) {
                uint64_t cur = res[i + j] + (uint64_t)a[i] * o.a[j] + carry;
                res[i + j] = cur % BASE;
                carry = cur / BASE;
            }
            size_t idx = i + o.a.size();
            while (carry > 0) {
                uint64_t cur = res[idx] + carry;
                res[idx] = cur % BASE;
                carry = cur / BASE;
                ++idx;
            }
        }
        BigInt r;
        r.a.assign(res.size(), 0);
        for (size_t i = 0; i < res.size(); ++i) r.a[i] = (uint32_t)res[i];
        r.trim();
        return r;
    }
};

BigInt binom(int N, int R) {
    if (R < 0 || R > N) return BigInt(0);
    if (R > N - R) R = N - R;
    BigInt res(1);
    for (int i = 1; i <= R; ++i) {
        res.mulSmall((uint64_t)(N - R + i));
        res.divSmall((uint64_t)i);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    // For n > 700 the maximum probability is below 1 percent.
    const int LIMIT = 700;

    while (T--) {
        long long n, k;
        cin >> n >> k;

        if (n > LIMIT || k < n || k > 6LL * n) {
            cout << 0 << '\n';
            continue;
        }

        int N = (int)n;
        int K = (int)k;
        int maxj = (K - N) / 6;

        // Inclusion-exclusion:
        // count = sum_j (-1)^j C(N,j) C(K-6j-1,N-1)
        BigInt A(1);
        BigInt B = binom(K - 1, N - 1);
        BigInt pos(0), neg(0);

        for (int j = 0; j <= maxj; ++j) {
            BigInt term = A.multiply(B);
            if (j & 1) neg.add(term);
            else pos.add(term);

            if (j == maxj) break;

            A.mulSmall((uint64_t)(N - j));
            A.divSmall((uint64_t)(j + 1));

            int curN = K - 6 * j - 1;
            int r = N - 1;
            for (int t = 0; t < 6; ++t) B.mulSmall((uint64_t)(curN - r - t));
            for (int t = 0; t < 6; ++t) B.divSmall((uint64_t)(curN - t));
        }

        BigInt C = pos;
        C.sub(neg);

        BigInt pw(1);
        for (int i = 0; i < N; ++i) pw.mulSmall(6);

        BigInt lhs = C;
        lhs.mulSmall(100);

        int ans = 0;
        for (int q = 100; q >= 0; --q) {
            BigInt tmp = pw;
            tmp.mulSmall((uint64_t)q);
            if (lhs.cmp(tmp) >= 0) {
                ans = q;
                break;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
