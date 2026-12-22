#include <bits/stdc++.h>
using namespace std;

vector<int> primes;

void sieve(int n) {
    vector<bool> is_prime(n+1, true);
    is_prime[0] = is_prime[1] = false;
    for(int i=2;i<=n;++i) {
        if(is_prime[i]) {
            primes.push_back(i);
            for(int j=i*i;j<=n;j+=i)
                is_prime[j]=false;
        }
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    sieve(500);
    int t; cin >> t;
    while(t--) {
        int a, b;
        cin >> a >> b;
        if(a > b) swap(a,b);
        vector<int> out;
        for(int p: primes)
            if(p >= a && p <= b) out.push_back(p);
        for(size_t i=0; i<out.size(); ++i) {
            if(i) cout << ',';
            cout << out[i];
        }
        cout << '\n';
    }
    return 0;
}