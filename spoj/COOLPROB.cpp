#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        long long X;
        scanf("%d %lld", &N, &X);
        if (N < 3) {
            out += "0.000000\n";
            continue;
        }
        vector<int> h(N);
        h[0] = (int)(X % 10007);
        for (int i = 1; i < N; ++i) h[i] = (int)((long long)h[i - 1] * X % 10007);
        sort(h.begin(), h.end());
        long long goodTriples = 0;
        for (int i = 0; i < N; ) {
            int j = i;
            while (j < N && h[j] == h[i]) ++j;
            long long c = j - i;
            long long less = i;
            goodTriples += c * less * (less - 1);
            i = j;
        }
        long double denom = (long double)N * (N - 1) * (N - 2);
        long double prob = (long double)goodTriples / denom;
        long double scoreSum = 0.0L, cur = 0.99L;
        for (int pos = 2; pos <= N - 1; ++pos) {
            scoreSum += cur;
            cur *= 0.99L;
        }
        long double expected = prob * scoreSum;
        char buf[64];
        snprintf(buf, sizeof(buf), "%.6Lf\n", expected);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
