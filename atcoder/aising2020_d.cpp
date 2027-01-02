#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[200005];
    scanf("%s", buf);
    string x(buf);
    int c = 0;
    for (int i = 0; i < n; i++) if (x[i] == '1') c++;
    vector<int> f(n + 2, 0);
    for (int v = 1; v <= n + 1; v++) {
        int pc = __builtin_popcount((unsigned)v);
        f[v] = 1 + f[v % pc];
    }
    int mp = c + 1, mm = c - 1;
    vector<long long> pp(n + 1), pm(n + 1);
    pp[0] = 1 % mp;
    for (int i = 1; i <= n; i++) pp[i] = pp[i - 1] * 2 % mp;
    if (mm > 0) { pm[0] = 1 % mm; for (int i = 1; i <= n; i++) pm[i] = pm[i - 1] * 2 % mm; }
    long long rp = 0, rm = 0;
    for (int i = 0; i < n; i++) rp = (rp * 2 + (x[i] - '0')) % mp;
    if (mm > 0) for (int i = 0; i < n; i++) rm = (rm * 2 + (x[i] - '0')) % mm;
    for (int i = 0; i < n; i++) {
        int e = n - 1 - i;
        long long res;
        if (x[i] == '0') {
            long long r = (rp + pp[e]) % mp;
            res = 1 + f[(int)r];
        } else {
            if (mm == 0) { res = 0; }
            else {
                long long r = ((rm - pm[e]) % mm + mm) % mm;
                res = 1 + f[(int)r];
            }
        }
        printf("%lld\n", res);
    }
    return 0;
}
