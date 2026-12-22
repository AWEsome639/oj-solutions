#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll n;
    cin >> n;
    ll res = n;
    ll x = n;
    for(ll i = 2; i*i <= x; ++i) {
        if(x % i == 0) {
            res = res / i * (i-1);
            while(x % i == 0)
                x /= i;
        }
    }
    if(x > 1)
        res = res / x * (x-1);
    cout << res << '\n';
    return 0;
}