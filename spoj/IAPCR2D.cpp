#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    const int MAXX = 110;
    const ull LIM = 18446744073709551615ULL;
    vector<int> primes;
    vector<bool> isp(MAXX + 1, true);
    isp[0] = isp[1] = false;
    for (int i = 2; i <= MAXX; ++i) if (isp[i]) {
        primes.push_back(i);
        if ((long long)i * i <= MAXX) for (int j = i * i; j <= MAXX; j += i) isp[j] = false;
    }
    vector<int> idx(MAXX + 1, -1);
    for (int i = 0; i < (int)primes.size(); ++i) idx[primes[i]] = i;
    vector<int> exps(primes.size(), 0);
    unordered_map<ull, int> mp;
    mp.reserve(MAXX * 2);
    for (int X = 1; X <= MAXX; ++X) {
        int x = X;
        for (int p : primes) {
            if ((long long)p * p > x) break;
            while (x % p == 0) { exps[idx[p]]++; x /= p; }
        }
        if (x > 1) exps[idx[x]]++;
        __int128 prod = 1;
        bool over = false;
        for (int e : exps) {
            if (e == 0) continue;
            prod *= (e + 1);
            if (prod > (__int128)LIM) { over = true; break; }
        }
        if (!over) {
            ull d = (ull)prod;
            if (!mp.count(d)) mp[d] = X;
        }
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    char buf[64];
    while (t--) {
        ull n;
        scanf("%llu", &n);
        auto it = mp.find(n);
        if (it == mp.end()) out += "nai\n";
        else { int len = snprintf(buf, sizeof(buf), "%d\n", it->second); out.append(buf, len); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
