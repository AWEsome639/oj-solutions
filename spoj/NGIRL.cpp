#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull isqrt(ull x) {
    ull r = (ull)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}
int main() {
    const int LIM = 100000;
    vector<bool> isp(LIM + 1, true);
    vector<int> primes;
    isp[0] = isp[1] = false;
    for (int i = 2; i <= LIM; ++i) if (isp[i]) {
        primes.push_back(i);
        if ((long long)i * i <= LIM) for (int j = i * i; j <= LIM; j += i) isp[j] = false;
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ull N, K;
        scanf("%llu %llu", &N, &K);
        ull rN = isqrt(N), rK = isqrt(K);
        int total = (int)(upper_bound(primes.begin(), primes.end(), (int)rN) - primes.begin());
        int leK = (int)(upper_bound(primes.begin(), primes.end(), (int)rK) - primes.begin());
        int liked = total - min(total, leK);
        out += to_string(total) + " " + to_string(liked) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
