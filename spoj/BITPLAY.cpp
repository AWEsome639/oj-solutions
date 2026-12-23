#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long N;
        int K;
        scanf("%lld %d", &N, &K);
        long long best = -1;
        long long prefix = 0;
        int c = 0;
        for (int i = 31; i >= 1; --i) {
            if ((N >> i) & 1LL) {
                int rem = K - c - 1;
                if (rem >= 0) {
                    long long M = prefix | 1LL; // mandatory lowest bit for oddness
                    int take = min(rem, i - 1);
                    for (int b = 0; b < take; ++b) {
                        int pos = (i - 1) - b;
                        M |= (1LL << pos);
                    }
                    if (M < N && M > best) best = M;
                }
                prefix |= (1LL << i);
                ++c;
            }
        }
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
