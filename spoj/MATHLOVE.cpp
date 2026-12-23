#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long Y;
        scanf("%lld", &Y);
        long long D = 1 + 8 * Y;
        long long r = (long long)sqrtl((long double)D);
        while ((r + 1) * (r + 1) <= D) ++r;
        while (r * r > D) --r;
        if (r * r != D || ((r - 1) & 1LL)) { out += "NAI\n"; continue; }
        long long n = (r - 1) / 2;
        if (n >= 0 && n * (n + 1) / 2 == Y) out += to_string(n) + "\n";
        else out += "NAI\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
