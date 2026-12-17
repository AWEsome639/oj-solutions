#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string A, B;
    if (!(cin >> A >> B)) return 0;
    int n = (int)A.size(), m = (int)B.size();

    int LCP = 0;
    while (LCP < n && LCP < m && A[LCP] == B[LCP]) LCP++;
    int RCS = 0;
    while (RCS < n && RCS < m && A[n - 1 - RCS] == B[m - 1 - RCS]) RCS++;

    vector<int> pref(n + 1, 0);
    for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + (A[i] - '0');

    int maxSum = 9 * n;
    for (int i = 0; i < m && i <= LCP; i++) {
        int val = 0;
        for (int len = 1; len <= 7 && i + len <= m; len++) {
            val = val * 10 + (B[i + len - 1] - '0');
            if (len > 1 && B[i] == '0') continue;
            if (val > maxSum) break;
            int suf = m - (i + len);
            if (suf > RCS) continue;
            int r = n - suf;
            if (r <= i) continue;
            if (pref[r] - pref[i] == val) {
                printf("%d %d\n", i + 1, r);
                return 0;
            }
        }
    }
    return 0;
}
