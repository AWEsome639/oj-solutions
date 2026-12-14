#include <bits/stdc++.h>
using namespace std;

int main() {
    string A, B;
    cin >> A >> B;
    int NA = A.size(), NB = B.size();

    int LCP = 0;
    while (LCP < NA && LCP < NB && A[LCP] == B[LCP]) LCP++;
    int RCS = 0;
    while (RCS < NA && RCS < NB && A[NA - 1 - RCS] == B[NB - 1 - RCS]) RCS++;

    vector<long long> pref(NA + 1, 0);
    for (int i = 0; i < NA; i++) pref[i + 1] = pref[i] + (A[i] - '0');

    int bestL = -1, bestR = -1;
    for (int p = 0; p <= LCP; p++) {
        for (int s = 0; s <= RCS; s++) {
            if (p + s >= NA) continue;
            int rlen = NB - p - s;
            if (rlen < 0 || rlen > 7) continue;
            long long sumG = pref[NA - s] - pref[p];
            long long val = 0;
            for (int k = p; k < NB - s; k++) val = val * 10 + (B[k] - '0');
            if (sumG == val) {
                int L = p + 1, R = NA - s;
                if (L > bestL || (L == bestL && R > bestR)) { bestL = L; bestR = R; }
            }
        }
    }
    printf("%d %d\n", bestL, bestR);
    return 0;
}
// Time: O(NA * 7), Memory: O(NA)
