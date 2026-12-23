#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char buf[1000005];
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        scanf("%s", buf);
        int n = (int)strlen(buf);
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int j = pi[i - 1];
            while (j > 0 && buf[i] != buf[j]) j = pi[j - 1];
            if (buf[i] == buf[j]) ++j;
            pi[i] = j;
        }
        int ans = 0;
        int l = pi[n - 1];
        while (l > 0) {
            ++ans;
            l = pi[l - 1];
        }
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
