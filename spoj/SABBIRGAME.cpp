#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        long long sum = 0, minPref = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            long long x;
            scanf("%lld", &x);
            sum += x;
            if (sum < minPref) minPref = sum;
        }
        long long ans = 1 - minPref;
        if (ans < 0) ans = 0;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
