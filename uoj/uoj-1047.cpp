#include <cstdio>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>
using namespace std;
typedef long long ll;
static inline ll gcdll(ll x, ll y) { while (y) { ll t = x % y; x = y; y = t; } return x < 0 ? -x : x; }
typedef unsigned long long ull;

static const int MAXM = 100;

static vector<int> primes;
static void sieve() {
    const int N = 31623;
    vector<bool> comp(N + 1, false);
    for (int i = 2; i <= N; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((ll)i * i <= N)
                for (ll j = (ll)i * i; j <= N; j += i) comp[(int)j] = true;
        }
    }
}

// factorize n (n <= 1e9) -> (prime, exponent)
static vector<pair<int,int> > factor(int n) {
    vector<pair<int,int> > f;
    for (size_t i = 0; i < primes.size() && (ll)primes[i] * primes[i] <= n; i++) {
        int p = primes[i];
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            f.push_back(make_pair(p, e));
        }
    }
    if (n > 1) f.push_back(make_pair(n, 1));
    return f;
}

static void genDivisors(const vector<pair<int,int> > &f, vector<ll> &out, size_t idx = 0, ll cur = 1) {
    if (idx == f.size()) { out.push_back(cur); return; }
    ll v = 1;
    for (int e = 0; e <= f[idx].second; e++) {
        genDivisors(f, out, idx + 1, cur * v);
        v *= f[idx].first;
    }
}

int main() {
    sieve();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string output;
    output.reserve(1 << 20);
    char buf[32];
    for (int tc = 0; tc < T; tc++) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        ll g = gcdll(a, b);
        ll A = a / g, B = b / g;   // target price ratio A/B, A < B
        vector<ll> ans;
        ans.reserve(MAXM);
        while (true) {
            ll G = B - A;                    // reduced gap = chain cost
            if (G <= (ll)(MAXM - (int)ans.size())) {
                for (ll x = A + 1; x <= B; x++) ans.push_back(x);
                break;
            }
            // choose the smallest divisor x of B with x*G > B  (i.e. residual < 1)
            vector<pair<int,int> > f = factor((int)B);
            vector<ll> divs;
            divs.reserve(2048);
            genDivisors(f, divs);
            ll best = -1;
            for (size_t i = 0; i < divs.size(); i++) {
                ll x = divs[i];
                if (x >= 2 && x * G > B && (best < 0 || x < best)) best = x;
            }
            if (best < 0) best = B;          // x = B always works since G >= 1
            ll x = best;
            ans.push_back(x);
            // residual price ratio: A*x / (B*(x-1)), then fully reduce
            ll num = A * x, den = B * (x - 1);
            ll g2 = gcdll(num, den);
            A = num / g2; B = den / g2;
            if ((int)ans.size() >= MAXM) break; // safety (should never trigger)
        }
        snprintf(buf, sizeof(buf), "%d\n", (int)ans.size());
        output += buf;
        for (size_t i = 0; i < ans.size(); i++) {
            snprintf(buf, sizeof(buf), "%lld%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
            output += buf;
        }
    }
    fputs(output.c_str(), stdout);
    return 0;
}
