#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        char buf[10005];
        scanf("%s", buf);
        string s = buf;
        long long cnt[10] = {0};
        for (char ch : s) {
            int d = ch - '0';
            long long add = 1;
            for (int e = 0; e < d; ++e) {
                add += cnt[e];
                if (add >= MOD) add -= MOD;
            }
            cnt[d] += add;
            if (cnt[d] >= MOD) cnt[d] -= MOD;
        }
        long long ans = 0;
        for (int d = 0; d < 10; ++d) { ans += cnt[d]; if (ans >= MOD) ans -= MOD; }
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
