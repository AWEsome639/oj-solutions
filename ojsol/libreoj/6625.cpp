#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 20190601;

ll N, B;
int pcnt;
vector<ll> prime;
vector<ll> w;
vector<int> id1, id2;
vector<ll> pi;   // pi(x): number of primes <= x
vector<ll> psum; // sum of primes <= x, mod MOD
vector<ll> sp;   // prefix prime sum mod MOD

int getId(ll x){
    if(x <= B) return id1[x];
    return id2[N / x];
}

void sieve(int lim){
    vector<bool> comp(lim + 1, false);
    for(int i = 2; i <= lim; i++){
        if(!comp[i]){
            prime.push_back(i);
            for(ll j = (ll)i * i; j <= lim; j += i) comp[j] = true;
        }
    }
    pcnt = (int)prime.size();
    sp.assign(pcnt + 1, 0);
    for(int i = 0; i < pcnt; i++) sp[i + 1] = (sp[i] + prime[i]) % MOD;
}

unordered_map<ll, ll> memo;

// count q in [1, m] with minpf(q) >= prime[j] (q=1 counted), j 0-based
ll H(ll m, int j){
    if(m < 2) return 1;
    int ix = getId(m);
    if(j >= pcnt || prime[j] * prime[j] > m) return 1 + max(0LL, pi[ix] - j);
    ll key = (ll)ix * (pcnt + 1) + j;
    auto it = memo.find(key);
    if(it != memo.end()) return it->second;
    ll res = 1 + pi[ix] - j;
    for(int k = j; k < pcnt && prime[k] * prime[k] <= m; k++){
        res += H(m / prime[k], k) - 1;
    }
    memo[key] = res;
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin >> N;
    if(N < 2){ cout << 0 << "\n"; return 0; }
    B = (ll)sqrt((double)N) + 2;
    sieve((int)B + 2);

    for(ll l = 1; l <= N;){
        ll q = N / l, r = N / q;
        w.push_back(q);
        l = r + 1;
    }
    int cnt = (int)w.size();
    id1.assign(B + 2, 0);
    id2.assign(B + 2, 0);
    pi.assign(cnt, 0);
    psum.assign(cnt, 0);
    for(int i = 0; i < cnt; i++){
        ll x = w[i];
        if(x <= B) id1[x] = i; else id2[N / x] = i;
        pi[i] = x - 1;
        psum[i] = ((__int128)x * (x + 1) / 2 - 1) % MOD;
    }
    for(int i = 1; i <= pcnt; i++){
        ll p = prime[i - 1];
        for(int j = 0; j < cnt && p * p <= w[j]; j++){
            ll q = w[j] / p;
            int ix = getId(q);
            pi[j] -= pi[ix] - (i - 1);
            psum[j] = (psum[j] - p * ((psum[ix] - sp[i - 1]) % MOD) % MOD + MOD) % MOD;
        }
    }

    int nix = getId(N);
    ll A = (psum[nix] - 2 * pi[nix]) % MOD;
    A = (A % MOD + MOD) % MOD;

    ll Bsum = 0;
    for(int k = 0; k < pcnt && prime[k] * prime[k] <= N; k++){
        ll m = N / prime[k];
        ll c = H(m, k) - 1;
        Bsum = (Bsum + (prime[k] - 1) % MOD * (c % MOD)) % MOD;
    }

    ll ans = (A + Bsum) % MOD;
    cout << ans << "\n";
    return 0;
}
