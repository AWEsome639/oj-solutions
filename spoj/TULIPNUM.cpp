#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N, q;
        scanf("%d %d", &N, &q);
        vector<int> pref(N + 1, 0);
        long long prev = 0;
        for (int i = 1; i <= N; ++i) {
            long long x;
            scanf("%lld", &x);
            if (i == 1) pref[i] = 0;
            else pref[i] = pref[i - 1] + (x != prev ? 1 : 0);
            prev = x;
        }
        out += "Case " + to_string(tc) + ":\n";
        for (int i = 0; i < q; ++i) {
            int l, r;
            scanf("%d %d", &l, &r);
            int ans = 1 + pref[r] - pref[l];
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
