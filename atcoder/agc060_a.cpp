#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[5005];
    scanf("%s", buf);
    string s(buf);
    vector<array<char,26>> ok(n);
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) ok[i][c] = (s[i] == '?') || (s[i] - 'a' == c);
    }
    static long long dp[26][26];
    for (int a = 0; a < 26; a++) for (int b = 0; b < 26; b++) dp[a][b] = 0;
    if (n >= 2) {
        for (int a = 0; a < 26; a++) if (ok[0][a])
            for (int b = 0; b < 26; b++) if (b != a && ok[1][b]) dp[a][b] = 1;
    }
    static long long ndp[26][26];
    for (int i = 2; i < n; i++) {
        long long col[26];
        for (int b = 0; b < 26; b++) { long long t = 0; for (int a = 0; a < 26; a++) t += dp[a][b]; col[b] = t % MOD; }
        for (int b = 0; b < 26; b++) for (int c = 0; c < 26; c++) {
            if (c == b || !ok[i][c]) { ndp[b][c] = 0; continue; }
            long long v = (col[b] - dp[c][b]) % MOD;
            if (v < 0) v += MOD;
            ndp[b][c] = v;
        }
        for (int b = 0; b < 26; b++) for (int c = 0; c < 26; c++) dp[b][c] = ndp[b][c];
    }
    long long ans = 0;
    if (n == 1) ans = (s[0] == '?') ? 26 : 1;
    else for (int a = 0; a < 26; a++) for (int b = 0; b < 26; b++) ans = (ans + dp[a][b]) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
