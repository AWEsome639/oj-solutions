#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 16);
    char buf[64];
    while (T--) {
        long long n;
        scanf("%lld", &n);
        long double term = 1.0L / (2.0L * (long double)(n + 1) * (long double)(n + 2));
        long double ans = 0.75L - term;
        snprintf(buf, sizeof(buf), "%.11Lf\n", ans);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
