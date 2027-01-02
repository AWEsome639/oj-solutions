#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    static char s[200005];
    scanf("%s", s);
    // prefix counts over 0-indexed string, cnt1[i] = #'1' in s[0..i-1]
    vector<int> cnt1(N + 1, 0), cnt2(N + 1, 0);
    vector<int> slash;
    for (int i = 0; i < N; i++) {
        cnt1[i + 1] = cnt1[i] + (s[i] == '1' ? 1 : 0);
        cnt2[i + 1] = cnt2[i] + (s[i] == '2' ? 1 : 0);
        if (s[i] == '/') slash.push_back(i);
    }
    while (Q--) {
        int L, R;
        scanf("%d %d", &L, &R);
        L--; R--;
        int lo = (int)(lower_bound(slash.begin(), slash.end(), L) - slash.begin());
        int hi = (int)(upper_bound(slash.begin(), slash.end(), R) - slash.begin()) - 1;
        if (lo > hi) { printf("0\n"); continue; }
        // A(p) = ones in [L, p-1], B(p) = twos in [p+1, R]; find last p with A<=B
        int a = lo, b = hi, best = lo - 1;
        while (a <= b) {
            int mid = (a + b) >> 1;
            int p = slash[mid];
            int A = cnt1[p] - cnt1[L];
            int B = cnt2[R + 1] - cnt2[p + 1];
            if (A <= B) { best = mid; a = mid + 1; }
            else b = mid - 1;
        }
        int ans = 1;  // at least "/" if a slash exists
        int cands[2] = { best, best + 1 };
        for (int t = 0; t < 2; t++) {
            int idx = cands[t];
            if (idx < lo || idx > hi) continue;
            int p = slash[idx];
            int A = cnt1[p] - cnt1[L];
            int B = cnt2[R + 1] - cnt2[p + 1];
            int m = min(A, B);
            ans = max(ans, 2 * m + 1);
        }
        printf("%d\n", ans);
    }
    return 0;
}
