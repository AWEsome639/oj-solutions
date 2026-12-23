#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        unsigned int xr = 0;
        for (int i = 0; i < N; ++i) {
            unsigned long long x;
            scanf("%llu", &x);
            if (x > 0 && (x & 1ULL) == 0) {
                xr ^= (unsigned int)__builtin_ctzll(x);
            }
        }
        if (xr != 0) out += "Puguh is the bestest player in teh wurld\n";
        else out += "Joke is the bestest player in teh wurld\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
