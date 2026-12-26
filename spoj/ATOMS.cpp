#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef unsigned __int128 u128;

int main() {
    int P;
    if (scanf("%d", &P) != 1) return 0;
    string out;
    while (P--) {
        ull N, K, M;
        scanf("%llu %llu %llu", &N, &K, &M);
        u128 cur = (u128)N;
        u128 mult = (u128)K;
        u128 lim = (u128)M;
        int t = 0;
        while (cur * mult <= lim) {
            cur *= mult;
            t++;
        }
        out += to_string(t);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
