#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    string out;
    while (N--) {
        char buf[2005];
        scanf("%s", buf);
        long long dp0 = 1, dp1 = 0, dp2 = 0, dp3 = 0;
        for (int i = 0; buf[i]; ++i) {
            char c = buf[i];
            if (c == 'K') {
                dp3 += dp2;
                dp1 += dp0;
            } else if (c == 'E') {
                dp2 += dp1;
            }
        }
        out += to_string(dp3);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
