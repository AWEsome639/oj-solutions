#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    const int SLIM = 31623;
    vector<bool> comp(SLIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= SLIM; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((long long)i * i <= SLIM) {
                for (int j = i * i; j <= SLIM; j += i) comp[j] = true;
            }
        }
    }
    ll a, b;
    int n;
    string out;
    while (scanf("%lld %lld %d", &a, &b, &n) == 3) {
        ll count = 0;
        for (ll x = a; x <= b; x++) {
            ll t = x;
            int divs = 1;
            if (t > 1) {
                for (size_t i = 0; i < primes.size(); i++) {
                    ll p = primes[i];
                    if (p * p > t) break;
                    if (t % p == 0) {
                        int e = 0;
                        while (t % p == 0) { t /= p; e++; }
                        divs *= (e + 1);
                    }
                }
                if (t > 1) divs *= 2;
            }
            if (divs == n) count++;
        }
        out += to_string(count);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
