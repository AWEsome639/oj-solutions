#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    const ull CAP = 4000000000000000000ULL;
    vector<ull> fib(100, 0);
    fib[1] = 1; fib[2] = 1;
    for (int i = 3; i < 100; ++i) {
        ull v = fib[i - 1] + fib[i - 2];
        fib[i] = min(CAP, v);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ull N;
        scanf("%llu", &N);
        int L = 1;
        while (fib[L + 2] - 1 < N) ++L;
        ull prevTotal = fib[L + 1] - 1;
        ull k = N - prevTotal; // 1-indexed among length L strings starting with 1 and no "11"
        if (L == 1) { puts("1"); continue; }
        string s;
        s.reserve(L);
        s.push_back('1');
        int prevBit = 1;
        for (int pos = 1; pos < L; ++pos) {
            if (prevBit == 1) {
                s.push_back('0');
                prevBit = 0;
            } else {
                int r = L - pos - 1;
                ull cnt0 = fib[r + 2];
                if (k <= cnt0) {
                    s.push_back('0');
                    prevBit = 0;
                } else {
                    k -= cnt0;
                    s.push_back('1');
                    prevBit = 1;
                }
            }
        }
        puts(s.c_str());
    }
    return 0;
}
