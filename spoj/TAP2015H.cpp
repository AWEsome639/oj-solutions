#include <bits/stdc++.h>
using namespace std;
static long long formM(long long n) {
    int d[20], c = 0;
    while (n > 0) { d[c++] = (int)(n % 10); n /= 10; }
    sort(d, d + c);
    long long m = 0;
    for (int i = 0; i < c; ++i) m = m * 10 + d[i];
    return m;
}
int main() {
    long long N;
    string out;
    while (scanf("%lld", &N) == 1) {
        if (N < 0) break;
        int steps = 0;
        while (N > 0) {
            N -= formM(N);
            ++steps;
        }
        out += to_string(steps);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
