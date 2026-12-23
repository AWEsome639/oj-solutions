#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long n;
        scanf("%lld", &n);
        long long r = (long long)sqrtl((long double)n);
        while ((r + 1) * (r + 1) <= n) ++r;
        while (r * r > n) --r;
        out += (r * r == n) ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
