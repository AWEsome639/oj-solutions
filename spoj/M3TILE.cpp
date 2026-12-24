#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static vector<int> trans[8];
static void gen(int mask, int nextMask, int pos, vector<int>& out) {
    if (pos == 3) { out.push_back(nextMask); return; }
    if (mask & (1 << pos)) { gen(mask, nextMask, pos + 1, out); return; }
    if (pos + 1 < 3 && !(mask & (1 << (pos + 1)))) {
        gen(mask | (1 << pos) | (1 << (pos + 1)), nextMask, pos + 2, out);
    }
    gen(mask | (1 << pos), nextMask | (1 << pos), pos + 1, out);
}
int main() {
    for (int m = 0; m < 8; ++m) gen(m, 0, 0, trans[m]);
    const int MAXN = 35;
    vector<ll> ans(MAXN + 1, 0);
    vector<ll> dp0(8, 0), dp1(8, 0);
    dp0[0] = 1;
    ans[0] = 1;
    for (int w = 1; w <= MAXN; ++w) {
        fill(dp1.begin(), dp1.end(), 0);
        for (int m = 0; m < 8; ++m) if (dp0[m])
            for (int nm : trans[m]) dp1[nm] += dp0[m];
        dp0.swap(dp1);
        ans[w] = dp0[0];
    }
    int n;
    while (scanf("%d", &n) == 1 && n != -1) {
        if (n <= MAXN) printf("%lld\n", ans[n]);
        else printf("0\n");
    }
    return 0;
}
