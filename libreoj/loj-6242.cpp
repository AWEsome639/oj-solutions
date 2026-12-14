#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

int main() {
    ll n;
    int k;
    scanf("%lld %d", &n, &k);

    ld lg;          // log10(n!)
    ll fact = 1;
    if (n <= 20) {
        for (ll i = 2; i <= n; i++) fact *= i;
        lg = log10l((ld)fact);
    } else {
        ld ln = (ld)n * logl((ld)n) - (ld)n + 0.5L * logl(2.0L * M_PI * (ld)n)
                + 1.0L / (12.0L * (ld)n);
        lg = ln / logl(10.0L);
    }

    ll E = (ll)floorl(lg);
    ld mant = powl(10.0L, lg - (ld)E);

    ll pow10k = 1;
    for (int i = 1; i < k; i++) pow10k *= 10;
    ll rounded = (ll)llroundl(mant * (ld)pow10k);
    if (rounded >= 10 * pow10k) {
        rounded /= 10;
        E++;
    }
    ll digit = rounded / pow10k;
    ll frac = rounded % pow10k;

    printf("%lld", digit);
    if (k > 1) {
        // zero-pad frac to k-1 digits, then strip trailing zeros
        string fs = to_string(frac);
        while ((int)fs.size() < k - 1) fs = "0" + fs;
        while (!fs.empty() && fs.back() == '0') fs.pop_back();
        if (!fs.empty()) printf(".%s", fs.c_str());
    }
    printf("e+%lld\n", E);
    return 0;
}
// Time: O(k), Memory: O(1)
