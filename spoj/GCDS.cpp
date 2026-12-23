#include <bits/stdc++.h>
using namespace std;
static const int MAXA = 10000000;
int main() {
    static int spf[MAXA + 1];
    for (int i = 2; i <= MAXA; ++i) {
        if (!spf[i]) {
            spf[i] = i;
            if ((long long)i * i <= MAXA) {
                for (long long j = 1LL * i * i; j <= MAXA; j += i)
                    if (!spf[j]) spf[j] = i;
            }
        }
    }
    static unsigned char bad[MAXA + 1];
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) {
            int x;
            scanf("%d", &x);
            while (x > 1) {
                int p = spf[x];
                bad[p] = 1;
                while (x % p == 0) x /= p;
            }
        }
        int ans = 2;
        while (bad[ans] || spf[ans] != ans) ++ans;
        out += to_string(ans);
        out.push_back('\n');
        // clear marks touched (scanning up to ans is not enough: need all marked)
        memset(bad, 0, sizeof(bad));
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
