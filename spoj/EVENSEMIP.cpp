#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    // primes up to 1e7 (sqrt(1e14))
    const int LIM = 10000000;
    vector<char> comp(LIM + 1, 0);
    for (int i = 2; (ll)i * i <= LIM; i++)
        if (!comp[i])
            for (ll j = (ll)i * i; j <= LIM; j += i) comp[(int)j] = 1;
    vector<int> primes;
    primes.reserve(664600);
    for (int i = 2; i <= LIM; i++) if (!comp[i]) primes.push_back(i);

    const int BLK = 1000000;
    vector<ull> rem(BLK);
    vector<unsigned char> cnt(BLK);
    vector<ll> run, best;

    while (T--) {
        ll N, M;
        scanf("%lld %lld", &N, &M);
        run.clear(); best.clear();
        bool hasBest = false;
        for (ll lo = N; lo <= M; lo += BLK) {
            ll hi = min(M, lo + BLK - 1);
            int len = (int)(hi - lo + 1);
            for (int i = 0; i < len; i++) { rem[i] = (ull)(lo + i); cnt[i] = 0; }
            for (size_t pi = 0; pi < primes.size(); pi++) {
                ll p = primes[pi];
                if (p * p > hi) break;
                ll st = ((lo + p - 1) / p) * p;
                for (ll v = st; v <= hi; v += p) {
                    int idx = (int)(v - lo);
                    if (rem[idx] % (ull)p == 0) {
                        do { rem[idx] /= (ull)p; cnt[idx]++; } while (rem[idx] % (ull)p == 0);
                    }
                }
            }
            for (int i = 0; i < len; i++) {
                int c = cnt[i] + (rem[i] > 1 ? 1 : 0);
                if (c != 2) continue;
                ll v = lo + i;
                if (v % 2 == 0) {
                    run.push_back(v);
                    if (!hasBest || run.size() > best.size()) { best = run; hasBest = true; }
                } else {
                    run.clear();
                }
            }
        }
        printf("%d\n", (int)best.size());
        for (size_t i = 0; i < best.size(); i++) printf(i ? " %lld" : "%lld", best[i]);
        printf("\n");
    }
    return 0;
}
