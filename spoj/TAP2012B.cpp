#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N;
    string out;
    while (scanf("%lld", &N) == 1 && N != -1) {
        long long cnt = 0;
        for (long long b = 1; b * b <= N; ++b) {
            // c = 0: a*b = N
            if (N % b == 0 && N / b >= b) ++cnt;
            for (long long c = 1; c <= b; ++c) {
                long long num = N - b * c;
                long long den = b + c;
                if (num <= 0) continue;
                if (num % den == 0) {
                    long long a = num / den;
                    if (a >= b) ++cnt;
                }
            }
        }
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
