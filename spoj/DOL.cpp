#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        long long N;
        scanf("%lld", &N);
        if (N == 0) { out += "Case " + to_string(tc) + ": 0\n"; continue; }
        while ((N & 1LL) == 0) N >>= 1;
        out += "Case " + to_string(tc) + ": " + to_string(N) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
