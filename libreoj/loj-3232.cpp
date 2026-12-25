#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
static ull gcd_ull(ull a, ull b) {
    while (b) { ull t = a % b; a = b; b = t; }
    return a;
}
struct SplitMix64Hash {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(ull x) const {
        static const ull FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
int main() {
    int z;
    if (scanf("%d", &z) != 1) return 0;
    vector<ull> qs(z);
    unordered_map<ull, int, SplitMix64Hash> id;
    id.reserve(z * 2 + 16);
    id.max_load_factor(0.5f);
    vector<int> qid(z);
    int distinct = 0;
    ull maxM = 0;
    for (int t = 0; t < z; t++) {
        ull M;
        scanf("%llu", &M);
        qs[t] = M;
        if (M > maxM) maxM = M;
        auto it = id.find(M);
        if (it == id.end()) {
            id.emplace(M, distinct);
            qid[t] = distinct++;
        } else {
            qid[t] = it->second;
        }
    }
    const ull INF = ULLONG_MAX;
    vector<ull> bestA(distinct, INF), bestB(distinct, INF);
    auto update = [&](ull M, ull a, ull b) {
        auto it = id.find(M);
        if (it == id.end()) return;
        int k = it->second;
        if (a < bestA[k] || (a == bestA[k] && b < bestB[k])) {
            bestA[k] = a;
            bestB[k] = b;
        }
    };
    // Length-2 intervals: a(a+1)=M, gcd(a,a+1)=1
    for (int k = 0; k < distinct; k++) {
        // find M for id k via loop over queries later; do per query instead
    }
    // Long intervals length >= 3
    // Upper bound i: i(i+1)(i+2)/2 <= maxM
    ull hi = 1;
    while (true) {
        __int128 cand = (__int128)(hi + 1) * (hi + 2) * (hi + 3) / 2;
        if (cand > (__int128)maxM) break;
        hi++;
    }
    // hi is max starting value satisfying bound
    const int MAXLEN = 42;
    for (ull i = 1; i <= hi; i++) {
        ull a = i, b = i + 1;
        // lcm(i, i+1) = i*(i+1) since coprime
        __int128 l128 = (__int128)a * b;
        if (l128 > (__int128)maxM) continue;
        ull l = (ull)l128;
        for (int len = 3; len <= MAXLEN; len++) {
            ull x = i + len - 1;
            ull g = gcd_ull(l, x);
            ull t = l / g;
            if (t > maxM / x) break;
            l = t * x;
            update(l, a, x);
        }
    }
    // Length-2 candidates
    for (int t = 0; t < z; t++) {
        ull M = qs[t];
        // a(a+1)=M  <=>  (2a+1)^2 = 4M+1
        __int128 D = (__int128)4 * M + 1;
        ull s = (ull)sqrt((long double)D);
        while ((__int128)s * s > D) s--;
        while ((__int128)(s + 1) * (s + 1) <= D) s++;
        if ((__int128)s * s == D && (s & 1ULL)) {
            ull a2 = (s - 1) / 2;
            if (a2 >= 1 && (__int128)a2 * (a2 + 1) == M) {
                int k = qid[t];
                if (a2 < bestA[k] || (a2 == bestA[k] && a2 + 1 < bestB[k])) {
                    bestA[k] = a2;
                    bestB[k] = a2 + 1;
                }
            }
        }
    }
    string out;
    for (int t = 0; t < z; t++) {
        int k = qid[t];
        if (bestA[k] == INF) out += "NIE\n";
        else {
            out += to_string(bestA[k]);
            out += ' ';
            out += to_string(bestB[k]);
            out += '\n';
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
