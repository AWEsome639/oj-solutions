#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<int> b(N);
        long long B = 0;
        for (int i = 0; i < N; ++i) { scanf("%d", &b[i]); B += b[i]; }
        sort(b.begin(), b.end());
        vector<long long> prefB(N + 1, 0), pref3(N + 1, 0);
        for (int i = 0; i < N; ++i) {
            prefB[i + 1] = prefB[i] + b[i];
            pref3[i + 1] = pref3[i] + llabs((long long)b[i] - 3LL);
        }
        long long best = LLONG_MAX;
        int maxY = (int)min((long long)N, B / 4);
        for (int y = 0; y <= maxY; ++y) {
            long long rem = B - 4LL * y;
            if (rem % 3 != 0) continue;
            long long xx = rem / 3;
            if (xx < 0 || xx + y > N) continue;
            int x = (int)xx;
            int z = N - x - y;
            long long cost0 = prefB[z];
            long long cost3 = pref3[z + x] - pref3[z];
            long long cost4 = 4LL * y - (prefB[N] - prefB[z + x]);
            long long cost = cost0 + cost3 + cost4;
            if (cost < best) best = cost;
        }
        if (best == LLONG_MAX) out += "Tresi gagal memuaskan gadisnya.\n";
        else { out += to_string(best / 2); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
