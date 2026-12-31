#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000007;
static const int MAXN = 1000000;
static int spf[MAXN + 1];
static int pr[80000];
static int K[10005], N[10005], ord[10005];
static int mu4[10005];
int main() {
    int npr = 0;
    for (int i = 2; i <= MAXN; i++) {
        if (!spf[i]) { spf[i] = i; pr[npr++] = i; }
        for (int j = 0; j < npr; j++) {
            long long v = (long long)pr[j] * i;
            if (v > MAXN || pr[j] > spf[i]) break;
            spf[(int)v] = pr[j];
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (T < 0) T = 0;
    for (int i = 0; i < T; i++) { scanf("%d %d", &K[i], &N[i]); ord[i] = i; }
    // group indices by k so one power table per alphabet size is enough
    int cntk[27]; memset(cntk, 0, sizeof(cntk));
    for (int i = 0; i < T; i++) { if (K[i] >= 1 && K[i] <= 26) cntk[K[i]]++; }
    int start[28]; start[0] = 0;
    for (int k = 1; k <= 26; k++) start[k] = start[k - 1] + cntk[k - 1];
    int cur[27]; memcpy(cur, start, sizeof(cur));
    for (int i = 0; i < T; i++) { int k = K[i]; if (k >= 1 && k <= 26) ord[cur[k]++] = i; }
    int res[10005];
    for (int k = 1; k <= 26; k++) {
        int lo = start[k], hi = start[k] + cntk[k];
        if (lo >= hi) continue;
        int mx = 1;
        for (int t = lo; t < hi; t++) { int n = N[ord[t]]; if (n > mx) mx = n; if (n < 1) { res[ord[t]] = 0; } }
        vector<int> pw(mx + 1);
        pw[0] = 1;
        for (int e = 1; e <= mx; e++) pw[e] = (int)((long long)pw[e - 1] * k % MOD);
        for (int t = lo; t < hi; t++) {
            int idx = ord[t], n = N[idx];
            if (n < 1) continue;
            int q[10], c = 0, x = n;
            while (x > 1) { int p = spf[x]; q[c++] = p; while (x % p == 0) x /= p; }
            long long ans = 0;
            int full = 1 << c;
            for (int m = 0; m < full; m++) {
                int d = 1, bits = 0;
                for (int b = 0; b < c; b++) if ((m >> b) & 1) { d *= q[b]; bits++; }
                if (bits & 1) ans -= pw[n / d]; else ans += pw[n / d];
                if (ans >= (long long)MOD << 4 || ans <= -((long long)MOD << 4)) ans %= MOD;
            }
            ans %= MOD; if (ans < 0) ans += MOD;
            res[idx] = (int)ans;
        }
        vector<int>().swap(pw);
    }
    char *buf = (char *)malloc(1 << 24);
    int pos = 0;
    for (int i = 0; i < T; i++) {
        char tmp[16]; int L = 0, v = res[i];
        if (v == 0) tmp[L++] = '0';
        while (v > 0) { tmp[L++] = (char)('0' + v % 10); v /= 10; }
        while (L > 0) buf[pos++] = tmp[--L];
        buf[pos++] = '\n';
    }
    fwrite(buf, 1, pos, stdout);
    return 0;
}
