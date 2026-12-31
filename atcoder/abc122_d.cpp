#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
string L = "ACGT";
bool ok4(const string &s) {
    if (s.find("AGC") != string::npos) return false;
    string t = s;
    for (int i = 0; i + 1 < (int)t.size(); i++) {
        string u = t; swap(u[i], u[i + 1]);
        if (u.find("AGC") != string::npos) return false;
    }
    return true;
}
int main() {
    int n; scanf("%d", &n);
    long long dp[4][4][4]; memset(dp, 0, sizeof(dp));
    for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) for (int c = 0; c < 4; c++) {
        string s; s += L[a]; s += L[b]; s += L[c];
        if (ok4(s)) dp[a][b][c] = 1;
    }
    if (n <= 3) {
        long long tot = 0;
        for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) for (int c = 0; c < 4; c++) tot += dp[a][b][c];
        printf("%lld\n", tot);
        return 0;
    }
    for (int len = 4; len <= n; len++) {
        long long nd[4][4][4]; memset(nd, 0, sizeof(nd));
        for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) for (int c = 0; c < 4; c++) {
            long long v = dp[a][b][c]; if (!v) continue;
            for (int d = 0; d < 4; d++) {
                string s; s += L[a]; s += L[b]; s += L[c]; s += L[d];
                if (ok4(s)) nd[b][c][d] = (nd[b][c][d] + v) % MOD;
            }
        }
        memcpy(dp, nd, sizeof(dp));
    }
    long long ans = 0;
    for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) for (int c = 0; c < 4; c++) ans = (ans + dp[a][b][c]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
