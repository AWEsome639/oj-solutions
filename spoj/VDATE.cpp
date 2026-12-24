#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long X, Y;
        scanf("%lld %lld", &X, &Y);
        if (Y > X) { out += "0\n"; continue; }
        if (X == Y) { out += "-1\n"; continue; }
        long long S = X - Y;
        long long cnt = 0;
        for (long long d = 1; d * d <= S; ++d) {
            if (S % d == 0) {
                if (d > Y) ++cnt;
                long long d2 = S / d;
                if (d2 != d && d2 > Y) ++cnt;
            }
        }
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
