#include <bits/stdc++.h>
using namespace std;
static const int MAXS = 200 * 2500;
static bitset<MAXS + 1> dp;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        dp.reset();
        dp[0] = 1;
        int sumD = 0;
        for (int i = 0; i < N; ++i) {
            int x, y;
            scanf("%d %d", &x, &y);
            int d = abs(x - y);
            sumD += d;
            dp |= (dp << d);
        }
        int best = sumD;
        for (int s = 0; s <= sumD; ++s) {
            if (dp[s]) {
                int diff = abs(sumD - 2 * s);
                if (diff < best) best = diff;
            }
        }
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
