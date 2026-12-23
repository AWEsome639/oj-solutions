#include <bits/stdc++.h>
using namespace std;
static long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        long long a, b, c;
        scanf("%lld %lld %lld", &a, &b, &c);
        out += "Case " + to_string(tc) + ": ";
        out += (c % gcdll(a, b) == 0) ? "Yes\n" : "No\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
