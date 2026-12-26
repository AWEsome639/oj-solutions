#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static ll ways[11][91];
static bool prime_[91];

static ll countUpTo(ll X) {
    if (X <= 0) return 0;
    char buf[24];
    snprintf(buf, sizeof(buf), "%lld", X);
    int n = (int)strlen(buf);
    ll res = 0;
    int prefixSum = 0;
    for (int i = 0; i < n; i++) {
        int cur = buf[i] - '0';
        int rem = n - i - 1;
        for (int d = 0; d < cur; d++) {
            int base = prefixSum + d;
            for (int ps = 2; ps <= 89; ps++) {
                if (!prime_[ps]) continue;
                int need = ps - base;
                if (need >= 0 && need <= 9 * rem) res += ways[rem][need];
            }
        }
        prefixSum += cur;
    }
    if (prime_[prefixSum]) res++;
    return res;
}

int main() {
    memset(ways, 0, sizeof(ways));
    ways[0][0] = 1;
    for (int len = 1; len <= 9; len++) {
        for (int s = 0; s <= 90; s++) {
            ll w = 0;
            for (int d = 0; d <= 9 && d <= s; d++) w += ways[len - 1][s - d];
            ways[len][s] = w;
        }
    }
    memset(prime_, true, sizeof(prime_));
    prime_[0] = prime_[1] = false;
    for (int i = 2; i * i <= 90; i++)
        if (prime_[i]) for (int j = i * i; j <= 90; j += i) prime_[j] = false;
    int c;
    if (scanf("%d", &c) != 1) return 0;
    string out;
    while (c--) {
        ll f, t;
        scanf("%lld %lld", &f, &t);
        ll ans = countUpTo(t) - countUpTo(f - 1);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
