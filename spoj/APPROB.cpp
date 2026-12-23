#include <bits/stdc++.h>
using namespace std;
static long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 24);
    while (T--) {
        long long n;
        scanf("%lld", &n);
        long long oddA = (n + 1) / 2, evenA = n / 2;
        long long oddC = (3 * n + 1) / 2, evenC = (3 * n) / 2;
        long long good = oddA * oddC + evenA * evenC;
        long long total = 6LL * n * n * n;
        long long g = gcdll(good, total);
        out += to_string(good / g);
        out.push_back('/');
        out += to_string(total / g);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
