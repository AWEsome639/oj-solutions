#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        char sb[105], tb[105];
        scanf("%s %s", sb, tb);
        string s = sb, t = tb;
        int L = (int)s.size();
        long long rs = 0, rt = 0;
        for (int i = 0; i < L; ++i) {
            rs = (rs * 26 + (s[i] - 'a')) % MOD;
            rt = (rt * 26 + (t[i] - 'a')) % MOD;
        }
        long long ans = (rt - rs - 1) % MOD;
        if (ans < 0) ans += MOD;
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
