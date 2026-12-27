#include <bits/stdc++.h>
// ASCII only comments

using namespace std;
typedef long long ll;

// Sieve primes up to 2000
vector<int> get_primes(int N) {
    vector<int> primes;
    vector<bool> is_prime(N+1, true);
    is_prime[0] = is_prime[1] = false;
    for(int i=2; i<=N; ++i) {
        if(is_prime[i]) {
            primes.push_back(i);
            for(int j=i*2; j<=N; j+=i) is_prime[j]=false;
        }
    }
    return primes;
}

// powmod: computes (a^b) % mod
ll powmod(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    while(b) {
        if(b&1) res = (res*a)%mod;
        a = (a*a)%mod;
        b >>= 1;
    }
    return res;
}

// Legendre formula: exponent of p in n!
int v_p(int n, int p) {
    int res = 0;
    while(n) {
        n /= p;
        res += n;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<int> primes = get_primes(2000);

    int T;
    cin >> T;
    while(T--) {
        int m, n, K;
        cin >> m >> n >> K;
        if(K == 1) {
            cout << 0 << '\n';
            continue;
        }
        int N = m + n;
        ll ans = 1;
        for(int p : primes) {
            if(p > N) break;
            int e = v_p(N, p) - v_p(m, p) - v_p(n, p);
            if(e > 0) {
                ans = (ans * powmod(p, e, K)) % K;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
