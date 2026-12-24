#include <bits/stdc++.h>
using namespace std;
static int pref[6][1000001];
int main() {
    const int MAXV = 1000000;
    const int MAXN = 1005;
    vector<bool> isp(MAXN + 1, true);
    isp[0] = isp[1] = false;
    for (int i = 2; i * i <= MAXN; ++i)
        if (isp[i]) for (int j = i * i; j <= MAXN; j += i) isp[j] = false;
    for (int n = 0; n <= 1000; ++n) {
        int m = n + 2;
        if (m > MAXN) break;
        long long num = 1LL * n * (n + 2);
        if (num > MAXV) break;
        bool pn = isp[n], pm = isp[m];
        if (pn && !pm) pref[1][num]++;
        if (!pn && pm) pref[2][num]++;
        if (pn && pm) pref[3][num]++;
        if (pn) pref[4][num]++;
        if (pm) pref[5][num]++;
    }
    for (int c = 1; c <= 5; ++c)
        for (int v = 1; v <= MAXV; ++v) pref[c][v] += pref[c][v - 1];
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    for (int tc = 1; tc <= t; ++tc) {
        int q;
        scanf("%d", &q);
        out += "Test Case :#" + to_string(tc) + ":\n";
        for (int qi = 1; qi <= q; ++qi) {
            int c, a, b;
            scanf("%d %d %d", &c, &a, &b);
            int ans = 0;
            if (a <= b) ans = pref[c][b] - (a > 0 ? pref[c][a - 1] : 0);
            out += "Query :#" + to_string(qi) + ": " + to_string(ans) + "\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
