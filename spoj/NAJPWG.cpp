#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MAXN = 100000;
    vector<int> phi(MAXN + 1);
    for (int i = 0; i <= MAXN; ++i) phi[i] = i;
    for (int p = 2; p <= MAXN; ++p) {
        if (phi[p] == p) {
            for (int j = p; j <= MAXN; j += p) phi[j] -= phi[j] / p;
        }
    }
    phi[1] = 1;
    vector<long long> pref(MAXN + 1, 0);
    for (int i = 1; i <= MAXN; ++i) pref[i] = pref[i - 1] + phi[i];
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        long long total = 1LL * N * (N + 1) / 2;
        long long ans = total - pref[N];
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
