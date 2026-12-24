#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    string s;
    while (cin >> s) {
        if (s == "*") break;
        ll L = 1;
        for (int i = 1; i <= (int)s.size(); ++i) {
            if (s[i - 1] == 'Y') L = L / mygcd(L, (ll)i) * i;
        }
        bool possible = true;
        for (int i = 1; i <= (int)s.size(); ++i) {
            if (s[i - 1] == 'N' && L % i == 0) { possible = false; break; }
        }
        printf("%lld\n", possible ? L : -1LL);
    }
    return 0;
}
