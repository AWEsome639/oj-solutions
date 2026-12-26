#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    char buf[64];
    while (t--) {
        unsigned long long n;
        scanf("%llu", &n);
        unsigned long long p = 1;
        for (unsigned long long i = 0; i < n; i++) p *= 3ULL;
        snprintf(buf, sizeof(buf), "%llu\n", p - 1);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
