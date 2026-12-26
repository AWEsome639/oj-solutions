#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    char buf[64];
    while (t--) {
        scanf("%s", buf);
        string s(buf);
        size_t pos = s.find('.');
        ll intPart = 0;
        ll den = 1;
        ll frac = 0;
        if (pos == string::npos) {
            intPart = atoll(s.c_str());
        } else {
            intPart = atoll(s.substr(0, pos).c_str());
            string f = s.substr(pos + 1);
            while (f.size() < 4) f.push_back('0');
            // only up to actual digits matter; compute denominator as 10^len
            string orig = s.substr(pos + 1);
            frac = atoll(orig.c_str());
            for (size_t i = 0; i < orig.size(); i++) den *= 10;
        }
        ll num = intPart * den + frac;
        ll g = gcdll(num, den);
        printf("%lld\n", den / g);
    }
    return 0;
}
