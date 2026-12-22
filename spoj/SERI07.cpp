#include <bits/stdc++.h>
using namespace std;

vector<int> primes;

void sieve(int limit) {
    vector<bool> is_prime(limit+1, true);
    is_prime[0] = is_prime[1] = false;
    for(int i = 2; i*i <= limit; ++i) {
        if(is_prime[i]) {
            for(int j = i*i; j <= limit; j += i) is_prime[j] = false;
        }
    }
    for(int i = 2; i <= limit; ++i) {
        if(is_prime[i]) primes.push_back(i);
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    // We need 3*n primes for n up to 10000 --> up to 30000 primes,
    // the 30000th prime is around 350,381, so sieve up to say 360,000.
    sieve(360000);
    vector<long long> terms;
    int max_n = 0;
    vector<int> queries(t);
    for(int i=0; i<t; ++i) {
        cin >> queries[i];
        if(queries[i] > max_n) max_n = queries[i];
    }
    terms.reserve(max_n);
    for(int k = 0; k < max_n; ++k) {
        long long val = 1LL * primes[3*k] * primes[3*k+1] + primes[3*k+2];
        terms.push_back(val);
    }
    for(int i=0; i<t; ++i) {
        for(int j=0; j<queries[i]; ++j) {
            if(j) cout << ' ';
            cout << terms[j];
        }
        cout << '\n';
    }
    return 0;
}