#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int na, nb, nc;
        scanf("%d %d %d", &na, &nb, &nc);
        vector<long long> A(na), B(nb), C(nc);
        for (int i = 0; i < na; ++i) scanf("%lld", &A[i]);
        for (int i = 0; i < nb; ++i) scanf("%lld", &B[i]);
        for (int i = 0; i < nc; ++i) scanf("%lld", &C[i]);
        sort(A.begin(), A.end()); sort(B.begin(), B.end()); sort(C.begin(), C.end());
        int i = 0, j = 0, k = 0;
        long long best = LLONG_MAX;
        while (i < na && j < nb && k < nc) {
            long long mn = min(A[i], min(B[j], C[k]));
            long long mx = max(A[i], max(B[j], C[k]));
            best = min(best, 2LL * (mx - mn));
            if (A[i] == mn) ++i;
            else if (B[j] == mn) ++j;
            else ++k;
        }
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
