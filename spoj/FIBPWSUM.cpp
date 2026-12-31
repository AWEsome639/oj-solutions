#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

ll pw(ll b, ll e, ll m){ ll r = 1 % m; b %= m; while (e > 0){ if (e & 1) r = (__int128)r * b % m; b = (__int128)b * b % m; e >>= 1; } return r; }
ll inv(ll a){ return pw((a % MOD + MOD) % MOD, MOD - 2, MOD); }

// fibonacci pair fast doubling
void fibpair(ll n, ll &fn, ll &fn1){
    if (n == 0){ fn = 0; fn1 = 1; return; }
    ll a, b; fibpair(n >> 1, a, b);
    ll c = (__int128)a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
    ll d = ((__int128)a * a + (__int128)b * b) % MOD;
    if (n & 1){ fn = d; fn1 = (c + d) % MOD; }
    else { fn = c; fn1 = d; }
}

// Berlekamp-Massey over MOD: returns rec with s[n] = sum_{i=1..L} rec[i-1]*s[n-i]
vector<ll> BM(const vector<ll> &s){
    vector<ll> C(1, 1), B(1, 1);
    ll L = 0, m = 1, b = 1;
    for (size_t n = 0; n < s.size(); n++){
        ll d = s[n] % MOD;
        for (ll i = 1; i <= L; i++) d = (d + C[(size_t)i] * s[n - (size_t)i]) % MOD;
        if (d == 0){ m++; continue; }
        vector<ll> T = C;
        ll coef = d * inv(b) % MOD;
        if (C.size() < B.size() + (size_t)m) C.resize(B.size() + (size_t)m, 0);
        for (size_t i = 0; i < B.size(); i++) C[i + (size_t)m] = (C[i + (size_t)m] - coef * B[i] % MOD + MOD) % MOD;
        if (2 * L <= (ll)n){
            L = (ll)n + 1 - L; B = T; b = d; m = 1;
        } else m++;
    }
    vector<ll> rec((size_t)L);
    for (ll i = 1; i <= L; i++) rec[(size_t)(i - 1)] = (MOD - C[(size_t)i] % MOD) % MOD;
    return rec;
}

// s[n] for linear recurrence, Kitamasa
ll kitamasa(const vector<ll> &rec, const vector<ll> &init, ll n){
    size_t L = rec.size();
    if (L == 0) return 0;
    if (n < (ll)init.size()) return init[(size_t)n];
    vector<ll> c(L, 0), base(L, 0);
    c[0] = 1;
    if (L == 1) base[0] = rec[0];
    else base[1] = 1;
    ll e = n;
    while (e > 0){
        if (e & 1){
            vector<ll> t(2 * L - 1, 0);
            for (size_t i = 0; i < L; i++) if (c[i]) for (size_t j = 0; j < L; j++) if (base[j])
                t[i + j] = (t[i + j] + c[i] * base[j]) % MOD;
            for (size_t i = 2 * L - 2; i + 1 > L; i--){
                ll v = t[i]; if (!v) continue; t[i] = 0;
                for (size_t k = 0; k < L; k++) t[i - 1 - k] = (t[i - 1 - k] + v * rec[k]) % MOD;
            }
            for (size_t i = 0; i < L; i++) c[i] = t[i];
        }
        vector<ll> t(2 * L - 1, 0);
        for (size_t i = 0; i < L; i++) if (base[i]) for (size_t j = 0; j < L; j++) if (base[j])
            t[i + j] = (t[i + j] + base[i] * base[j]) % MOD;
        for (size_t i = 2 * L - 2; i + 1 > L; i--){
            ll v = t[i]; if (!v) continue; t[i] = 0;
            for (size_t k = 0; k < L; k++) t[i - 1 - k] = (t[i - 1 - k] + v * rec[k]) % MOD;
        }
        for (size_t i = 0; i < L; i++) base[i] = t[i];
        e >>= 1;
    }
    ll ans = 0;
    for (size_t i = 0; i < L && i < init.size(); i++) ans = (ans + c[i] * init[i]) % MOD;
    return ans;
}

int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++){
        ll N, C, K;
        scanf("%lld %lld %lld", &N, &C, &K);
        const int LTERM = 90;
        vector<ll> t; t.reserve(LTERM);
        ll run = 0;
        for (int i = 0; i < LTERM; i++){
            ll f, f1; fibpair((ll)i * C, f, f1);
            ll v = pw(f, K, MOD);
            run = (run + v) % MOD;
            t.push_back(run);
        }
        vector<ll> rec = BM(t);
        ll ans;
        if (N < (ll)t.size()) ans = t[(size_t)N];
        else ans = kitamasa(rec, t, N);
        printf("Case %d: %lld\n", tc, ans % MOD);
    }
    return 0;
}
