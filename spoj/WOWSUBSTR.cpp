#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    int caseNo = 1;
    while (T--) {
        static char buf[500005];
        scanf("%s", buf);
        int n = (int)strlen(buf);
        int last[26];
        for (int i = 0; i < 26; ++i) last[i] = -1;
        int left = 0;
        ll ans = 0;
        for (int r = 0; r < n; ++r) {
            int c = buf[r] - 'a';
            if (last[c] + 1 > left) left = last[c] + 1;
            last[c] = r;
            ll k = r - left + 1;
            ans = (ans + k * (k + 1) / 2) % 100007;
        }
        out += "Case " + to_string(caseNo) + ": " + to_string(ans) + "\n";
        ++caseNo;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
