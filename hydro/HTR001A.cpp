#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long n, m, k, s;
        scanf("%lld %lld %lld %lld", &n, &m, &k, &s);
        long long mn = (1LL << 60);
        for (int i = 0; i < n; i++) {
            long long x;
            scanf("%lld", &x);
            if (x < mn) mn = x;
        }
        if (mn <= s) {
            out += "0\n";
        } else if (m == 0) {
            out += "Impossible!\n";
        } else {
            long long d = mn - s;
            long long ans = (d + m - 1) / m;
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
