#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;
using u128 = __uint128_t;
u64 gcd64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
u64 mulmod(u64 a, u64 b, u64 mod) { return (u64)((u128)a * b % mod); }
u64 powmod(u64 a, u64 e, u64 mod) {
    u64 r = 1 % mod; a %= mod;
    while (e) { if (e & 1) r = mulmod(r, a, mod); a = mulmod(a, a, mod); e >>= 1; }
    return r;
}
bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const u64 bases[] = {2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = powmod(a % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (u64 r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        u64 c = uniform_int_distribution<u64>(1, n - 1)(rng);
        u64 x = uniform_int_distribution<u64>(0, n - 1)(rng);
        u64 y = x, d = 1;
        auto f = [&](u64 v) { return (mulmod(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x); y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = gcd64(diff, n);
        }
        if (d != n) return d;
    }
}
void factor(u64 n, vector<u64> &out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    u64 d = pollard(n);
    factor(d, out); factor(n / d, out);
}
u64 smallestDivisorInRange(u64 n, u64 lo, u64 hi) {
    if (lo > hi || n == 0) return 0;
    vector<u64> fs;
    factor(n, fs);
    sort(fs.begin(), fs.end());
    vector<u64> divs{1};
    for (size_t i = 0; i < fs.size(); ) {
        size_t j = i;
        while (j < fs.size() && fs[j] == fs[i]) ++j;
        int e = (int)(j - i);
        u64 p = fs[i];
        size_t cur = divs.size();
        u64 mul = 1;
        for (int k = 1; k <= e; ++k) {
            mul *= p;
            for (size_t t = 0; t < cur; ++t) divs.push_back(divs[t] * mul);
        }
        i = j;
    }
    sort(divs.begin(), divs.end());
    auto it = lower_bound(divs.begin(), divs.end(), lo);
    if (it != divs.end() && *it <= hi) return *it;
    return 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N; u64 L, H;
        cin >> N >> L >> H;
        vector<u64> v(N);
        for (int i = 0; i < N; ++i) cin >> v[i];
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        int k = (int)v.size();
        u64 CAP = H + 1;
        vector<u64> pre(k + 1), suf(k + 1);
        pre[0] = 1;
        for (int i = 0; i < k; ++i) {
            if (pre[i] > H) { pre[i + 1] = CAP; continue; }
            u64 g = gcd64(pre[i], v[i]);
            u128 l = (u128)(pre[i] / g) * v[i];
            pre[i + 1] = (l > H) ? CAP : (u64)l;
        }
        suf[k] = 0;
        for (int i = k - 1; i >= 0; --i) suf[i] = gcd64(suf[i + 1], v[i]);
        u64 ans = 0;
        auto upd = [&](u64 y) { if (y && (ans == 0 || y < ans)) ans = y; };
        // boundary y < v[0]: y divides gcd(all)
        {
            u64 lo = max<u64>(L, 1);
            u64 hi = min<u64>(H, v[0] - 1);
            if (lo <= hi) upd(smallestDivisorInRange(suf[0], lo, hi));
        }
        // points y = v[i]
        for (int i = 0; i < k; ++i) {
            u64 y = v[i];
            if (y < L || y > H) continue;
            if (pre[i] > y || y % pre[i] != 0) continue;
            if (i + 1 < k) {
                if (suf[i + 1] % y != 0) continue;
            }
            upd(y);
        }
        // gaps v[i] < y < v[i+1]
        for (int i = 0; i + 1 < k; ++i) {
            u64 P = pre[i + 1];
            if (P > H) continue;
            u64 Q = suf[i + 1];
            if (Q % P != 0) continue;
            u64 lo = max<u64>(L, v[i] + 1);
            u64 hi = min<u64>(H, v[i + 1] - 1);
            if (lo > hi) continue;
            u64 tLo = (lo + P - 1) / P;
            u64 tHi = hi / P;
            if (tLo > tHi) continue;
            u64 R = Q / P;
            u64 t = smallestDivisorInRange(R, tLo, tHi);
            if (t) upd(P * t);
        }
        // boundary y > v[k-1]: multiple of lcm(all)
        {
            u64 P = pre[k];
            if (P <= H) {
                u64 lo = max<u64>(L, v[k - 1] + 1);
                if (lo <= H) {
                    u64 mult = (lo + P - 1) / P;
                    u64 y = P * mult;
                    if (y <= H) upd(y);
                }
            }
        }
        cout << "Case #" << tc << ": ";
        if (ans) cout << ans << '\n';
        else cout << "NO\n";
    }
    return 0;
}
