#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long N;
        int M;
        scanf("%lld %d", &N, &M);
        vector<long long> a(M);
        for (int i = 0; i < M; ++i) scanf("%lld", &a[i]);
        long long L = 1, U = N;
        long long S = 0; // collection offset relative to initial k
        long long eaten = 0;
        for (int i = 1; i < M; ++i) {
            long long d = a[i] - a[i - 1];
            if (d > 0) {
                // bag before = N - eaten - (k + S) >= d
                long long ub = N - eaten - S - d;
                if (ub < U) U = ub;
                S += d;
            } else if (d < 0) {
                long long diff = -d;
                // collection before = k + S > diff
                long long lb = diff + 1 - S;
                if (lb > L) L = lb;
                S -= diff;
            } else {
                // must have collection before >= 2, then eat one
                long long lb = 2 - S;
                if (lb > L) L = lb;
                S -= 1;
                eaten += 1;
            }
        }
        if (L <= U) out += to_string(L);
        else out += "-1";
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
