#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<long long> A(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &A[i]);
        long long prev = -1;
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            long long b;
            scanf("%lld", &b);
            if (!ok) continue;
            long long a = A[i];
            if (a < prev && b < prev) { ok = false; continue; }
            if (a >= prev && b >= prev) prev = min(a, b);
            else if (a >= prev) prev = a;
            else prev = b;
        }
        out += ok ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
