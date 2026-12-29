#include <bits/stdc++.h>
using namespace std;
static int solve(const string &s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    vector<int> d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        d1[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        d2[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
    vector<int> reach(n, 0);
    for (int i = 0; i < n; i++) {
        int L = i - d1[i] + 1, R = i + d1[i] - 1;
        if (R > reach[L]) reach[L] = R;
        if (d2[i] > 0) {
            int L2 = i - d2[i], R2 = i + d2[i] - 1;
            if (R2 > reach[L2]) reach[L2] = R2;
        }
    }
    int covered = -1, ptr = 0, cnt = 0;
    while (covered < n - 1) {
        int best = covered;
        while (ptr <= covered + 1 && ptr < n) {
            if (reach[ptr] > best) best = reach[ptr];
            ptr++;
        }
        if (best <= covered) break;
        covered = best;
        cnt++;
    }
    return cnt - 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) cout << solve(s) << "\n";
    return 0;
}
