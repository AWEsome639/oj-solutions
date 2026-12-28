#include <bits/stdc++.h>
using namespace std;

struct BigMod {
    int L, rem;
    long long topMod;
    vector<long long> a;
    static const long long BASE = 1000000000LL;

    BigMod() {}
    BigMod(int m) {
        L = (m + 8) / 9;
        rem = m % 9;
        if (rem == 0) rem = 9;
        topMod = 1;
        for (int i = 0; i < rem; ++i) topMod *= 10;
        a.assign(L, 0);
    }

    void parse(const string &s) {
        fill(a.begin(), a.end(), 0);
        int len = (int)s.size();
        int pos = 0;
        for (int i = len; i > 0; i -= 9) {
            int start = max(0, i - 9);
            string part = s.substr(start, i - start);
            long long val = 0;
            for (char c : part) val = val * 10 + (c - '0');
            if (pos < L) {
                a[pos] = val;
                if (pos == L - 1) a[pos] %= topMod;
            }
            ++pos;
        }
    }

    BigMod add(const BigMod &o) const {
        BigMod r = *this;
        long long carry = 0;
        for (int i = 0; i < L; ++i) {
            long long s = r.a[i] + o.a[i] + carry;
            r.a[i] = s % BASE;
            carry = s / BASE;
        }
        if (L > 0) r.a[L - 1] %= topMod;
        return r;
    }

    BigMod sub(const BigMod &o) const {
        BigMod r = *this;
        long long borrow = 0;
        for (int i = 0; i < L; ++i) {
            long long s = r.a[i] - o.a[i] - borrow;
            if (s < 0) {
                s += BASE;
                borrow = 1;
            } else borrow = 0;
            r.a[i] = s;
        }
        if (L > 0) r.a[L - 1] %= topMod;
        return r;
    }

    BigMod mul(const BigMod &o) const {
        BigMod r;
        r.L = L;
        r.rem = rem;
        r.topMod = topMod;
        r.a.assign(L, 0);
        vector<__int128> tmp(2 * L, 0);
        for (int i = 0; i < L; ++i) {
            if (a[i] == 0) continue;
            for (int j = 0; j < L; ++j) {
                tmp[i + j] += (__int128)a[i] * o.a[j];
            }
        }
        __int128 carry = 0;
        for (int i = 0; i < L; ++i) {
            __int128 cur = tmp[i] + carry;
            r.a[i] = (long long)(cur % BASE);
            carry = cur / BASE;
        }
        if (L > 0) r.a[L - 1] %= topMod;
        return r;
    }

    long long digitSquareSum() const {
        long long sum = 0;
        for (int i = 0; i < L; ++i) {
            long long v = a[i];
            for (int d = 0; d < 9; ++d) {
                if (i == L - 1 && d >= rem) break;
                int digit = v % 10;
                sum += (long long)digit * digit;
                v /= 10;
            }
        }
        return sum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    string l_str;
    cin >> n >> l_str >> k >> m;

    BigMod M(m);
    BigMod l_mod;
    l_mod.L = M.L;
    l_mod.rem = M.rem;
    l_mod.topMod = M.topMod;
    l_mod.a.assign(M.L, 0);
    l_mod.parse(l_str);

    vector<BigMod> coeff(n + 1);
    for (int i = 0; i <= n; ++i) {
        string s;
        cin >> s;
        coeff[i].L = M.L;
        coeff[i].rem = M.rem;
        coeff[i].topMod = M.topMod;
        coeff[i].a.assign(M.L, 0);
        coeff[i].parse(s);
    }

    // evaluate p at x = l + j for j = 0..n
    vector<BigMod> vals(n + 1);
    for (int j = 0; j <= n; ++j) {
        BigMod x = l_mod;
        BigMod one;
        one.L = M.L;
        one.rem = M.rem;
        one.topMod = M.topMod;
        one.a.assign(M.L, 0);
        one.a[0] = 1;
        if (j > 0) {
            BigMod addj;
            addj.L = M.L;
            addj.rem = M.rem;
            addj.topMod = M.topMod;
            addj.a.assign(M.L, 0);
            addj.a[0] = j;
            x = x.add(addj);
        }
        BigMod res;
        res.L = M.L;
        res.rem = M.rem;
        res.topMod = M.topMod;
        res.a.assign(M.L, 0);
        // Horner
        for (int i = 0; i <= n; ++i) {
            res = res.mul(x);
            res = res.add(coeff[i]);
        }
        vals[j] = res;
    }

    // forward differences
    vector<BigMod> diffs(n + 1);
    diffs[0] = vals[0];
    for (int order = 1; order <= n; ++order) {
        for (int j = 0; j <= n - order; ++j) {
            vals[j] = vals[j + 1].sub(vals[j]);
        }
        diffs[order] = vals[0];
    }

    // output k values
    for (int t = 0; t < k; ++t) {
        cout << diffs[0].digitSquareSum() << '\n';
        // update diffs
        for (int j = 0; j < n; ++j) {
            diffs[j] = diffs[j].add(diffs[j + 1]);
        }
    }

    return 0;
}
