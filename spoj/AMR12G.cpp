#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, M, K;
        scanf("%d %d %d", &N, &M, &K);
        vector<int> gain(N);
        ll base = 0;
        char row[128];
        for (int i = 0; i < N; ++i) {
            scanf("%s", row);
            int ones = 0;
            for (int j = 0; j < M; ++j) if (row[j] == '*') ++ones;
            base += ones;
            gain[i] = M - 2 * ones;
        }
        sort(gain.begin(), gain.end(), greater<int>());
        vector<ll> pref(N + 1, 0);
        for (int i = 0; i < N; ++i) pref[i + 1] = pref[i] + gain[i];
        int maxT = min(N, K);
        ll best = LLONG_MIN;
        for (int t = K & 1; t <= maxT; t += 2) {
            ll val = base + pref[t];
            if (val > best) best = val;
        }
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
