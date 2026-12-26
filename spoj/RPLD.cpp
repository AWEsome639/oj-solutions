#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; tc++) {
        int N, R;
        scanf("%d %d", &N, &R);
        unordered_set<long long> seen;
        seen.reserve(R * 2 + 10);
        bool bad = false;
        for (int i = 0; i < R; i++) {
            long long I, C;
            scanf("%lld %lld", &I, &C);
            long long key = (I << 32) ^ C;
            if (!seen.insert(key).second) bad = true;
        }
        out += "Scenario #";
        out += to_string(tc);
        out += ": ";
        out += bad ? "impossible\n" : "possible\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
