#include <bits/stdc++.h>
using namespace std;

// ---------- Arbitrary precision non-negative integer (base 1e9) ----------
struct Big {
    static const uint32_t BASE = 1000000000u;
    vector<uint32_t> a; // little-endian limbs

    Big(uint64_t v = 0) {
        if (v == 0) a.push_back(0);
        else {
            while (v) {
                a.push_back((uint32_t)(v % BASE));
                v /= BASE;
            }
        }
    }

    void trim() {
        while (a.size() > 1 && a.back() == 0) a.pop_back();
    }
    bool isZero() const { return a.size() == 1 && a[0] == 0; }
    bool isOne() const { return a.size() == 1 && a[0] == 1; }

    static Big fromString(const string& s) {
        Big r;
        r.a.clear();
        int i = (int)s.size();
        while (i > 0) {
            int j = max(0, i - 9);
            uint32_t v = 0;
            for (int k = j; k < i; ++k) v = v * 10u + (uint32_t)(s[k] - '0');
            r.a.push_back(v);
            i = j;
        }
        if (r.a.empty()) r.a.push_back(0);
        r.trim();
        return r;
    }

    string toString() const {
        if (isZero()) return "0";
        string s = to_string(a.back());
        char buf[16];
        for (int i = (int)a.size() - 2; i >= 0; --i) {
            snprintf(buf, sizeof(buf), "%09u", a[i]);
            s += buf;
        }
        return s;
    }

    uint32_t modSmall(uint32_t m) const {
        uint64_t rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i)
            rem = (rem * BASE + a[i]) % m;
        return (uint32_t)rem;
    }

    void divSmall(uint32_t m) {
        uint64_t rem = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            uint64_t cur = rem * BASE + a[i];
            a[i] = (uint32_t)(cur / m);
            rem = cur % m;
        }
        trim();
    }
};

static Big mulBig(const Big& x, const Big& y) {
    Big r;
    r.a.assign(x.a.size() + y.a.size(), 0);
    for (size_t i = 0; i < x.a.size(); ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < y.a.size(); ++j) {
            uint64_t cur = (uint64_t)r.a[i + j] +
                           (uint64_t)x.a[i] * y.a[j] + carry;
            r.a[i + j] = (uint32_t)(cur % Big::BASE);
            carry = cur / Big::BASE;
        }
        size_t k = i + y.a.size();
        while (carry) {
            if (k >= r.a.size()) r.a.push_back(0);
            uint64_t cur = (uint64_t)r.a[k] + carry;
            r.a[k] = (uint32_t)(cur % Big::BASE);
            carry = cur / Big::BASE;
            ++k;
        }
    }
    r.trim();
    return r;
}

static Big powBig(const Big& base, long long exp) {
    Big res(1), b = base;
    while (exp > 0) {
        if (exp & 1LL) res = mulBig(res, b);
        exp >>= 1;
        if (exp) b = mulBig(b, b);
    }
    return res;
}

// ---------- Factorization ----------
// Key is the decimal string of a prime factor. Under the problem constraints
// every prime factor is <= 100005; the string key also gracefully supports a
// leftover (out-of-constraint) prime factor without overflowing.
static map<string, int> factorize(const string& s,
                                  const vector<int>& primes,
                                  bool& bad) {
    map<string, int> res;
    Big cur = Big::fromString(s);
    if (cur.isZero()) {
        bad = true;
        return res;
    }
    for (size_t idx = 0; idx < primes.size(); ++idx) {
        if (cur.isOne()) break;
        int p = primes[idx];
        if (cur.modSmall((uint32_t)p) != 0) continue;
        int cnt = 0;
        do {
            cur.divSmall((uint32_t)p);
            ++cnt;
        } while (!cur.isOne() && cur.modSmall((uint32_t)p) == 0);
        res[to_string(p)] += cnt;
    }
    if (!cur.isOne()) {
        // Would violate the stated bound on prime factors; keep it as an
        // opaque prime key so the program still terminates gracefully.
        res[cur.toString()] += 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> primes;
    {
        const int LIM = 100005;
        vector<bool> comp(LIM + 1, false);
        for (int i = 2; i <= LIM; ++i) {
            if (!comp[i]) {
                primes.push_back(i);
                if ((long long)i * i <= LIM) {
                    for (long long j = (long long)i * i; j <= LIM; j += i)
                        comp[(size_t)j] = true;
                }
            }
        }
    }

    int T;
    while (cin >> T) {
        for (int tc = 0; tc < T; ++tc) {
            int N;
            if (!(cin >> N)) return 0;
            bool bad = false;

            vector<map<string, int>> X(N), Y(N);
            set<string> Px, Qy;

            for (int i = 0; i < N; ++i) {
                string xs, ys;
                if (!(cin >> xs >> ys)) return 0;
                X[i] = factorize(xs, primes, bad);
                Y[i] = factorize(ys, primes, bad);
                for (const auto& kv : X[i]) Px.insert(kv.first);
                for (const auto& kv : Y[i]) Qy.insert(kv.first);
            }

            bool consistent = !bad;
            // For each prime q appearing in any f(x), feasible ownership
            // options: (p, c) meaning q^c divides f(p) and q does not divide
            // any other f(p').
            map<string, vector<pair<string, int>>> feas;

            if (consistent) {
                for (const string& q : Qy) {
                    int i0 = -1, v = 0;
                    for (int i = 0; i < N; ++i) {
                        auto it = Y[i].find(q);
                        if (it != Y[i].end()) {
                            i0 = i;
                            v = it->second;
                            break;
                        }
                    }
                    vector<pair<string, int>> opts;
                    if (i0 != -1) {
                        // Candidate p must divide x_{i0} (otherwise
                        // c * e_{i0,p} = 0 != v).
                        for (const auto& kv : X[i0]) {
                            const string& p = kv.first;
                            int e0 = kv.second;
                            if (e0 <= 0 || v % e0 != 0) continue;
                            int c = v / e0;
                            bool ok = true;
                            for (int i = 0; i < N; ++i) {
                                auto itx = X[i].find(p);
                                int ei = (itx == X[i].end() ? 0 : itx->second);
                                auto ity = Y[i].find(q);
                                int vi = (ity == Y[i].end() ? 0 : ity->second);
                                if ((long long)ei * c != vi) {
                                    ok = false;
                                    break;
                                }
                            }
                            if (ok) opts.push_back({p, c});
                        }
                    }
                    if (opts.empty()) {
                        consistent = false;
                        break;
                    }
                    feas[q] = std::move(opts);
                }
            }

            int qn;
            if (!(cin >> qn)) return 0;
            for (int qi = 0; qi < qn; ++qi) {
                string ystr;
                if (!(cin >> ystr)) return 0;
                if (!consistent) {
                    cout << "NO\n";
                    continue;
                }
                bool qbad = false;
                map<string, int> D = factorize(ystr, primes, qbad);
                if (qbad) {
                    cout << "NO\n";
                    continue;
                }
                bool unique = true;
                for (const auto& kv : D) {
                    if (!Px.count(kv.first)) {
                        unique = false;
                        break;
                    }
                }
                if (!unique) {
                    cout << "NO\n";
                    continue;
                }

                Big ans(1);
                for (const string& q : Qy) {
                    long long E = -1;
                    for (const auto& pc : feas[q]) {
                        auto it = D.find(pc.first);
                        long long d = (it == D.end() ? 0 : it->second);
                        long long val = d * (long long)pc.second;
                        if (E == -1) E = val;
                        else if (E != val) {
                            unique = false;
                            break;
                        }
                    }
                    if (!unique) break;
                    if (E > 0) ans = mulBig(ans, powBig(Big::fromString(q), E));
                }
                if (!unique) {
                    cout << "NO\n";
                    continue;
                }
                cout << "YES " << ans.toString() << "\n";
            }
        }
    }
    return 0;
}
