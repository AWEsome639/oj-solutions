#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    string out;
    while (scanf("%d", &N) == 1 && N != -1) {
        vector<long long> P(N + 1);
        for (int i = 1; i <= N; ++i) scanf("%lld", &P[i]);
        bool ok = true;
        long long S = 0; // sum_{j>i} x_j
        for (int i = N; i >= 1; --i) {
            if (P[i] > i) { ok = false; break; }
            long long val = P[i] + S;
            if (val % i != 0) { ok = false; break; }
            long long x = val / i;
            S += x;
        }
        out += (ok ? "S\n" : "N\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
