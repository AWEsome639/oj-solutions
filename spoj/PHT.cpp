#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 i128;
static ull isqrt(ull n) {
    ull r = (ull)sqrtl((long double)n);
    while ((i128)(r + 1) * (r + 1) <= (i128)n) ++r;
    while ((i128)r * r > (i128)n) --r;
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        ull n;
        scanf("%llu", &n);
        ull ans = isqrt(n + 1) - 1;
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
