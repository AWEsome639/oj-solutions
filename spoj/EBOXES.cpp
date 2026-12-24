#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        long long N, K, Tsteps, F;
        scanf("%lld %lld %lld %lld", &N, &K, &Tsteps, &F);
        long long selected = (F - N) / (K - 1);
        long long total = N + K * selected;
        out += to_string(total);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
