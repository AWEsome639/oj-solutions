#include <bits/stdc++.h>
using namespace std;
static int dtab[100000];
static inline int dsum(long long x) {
    return dtab[x % 100000] + dtab[(x / 100000) % 100000] + dtab[(x / 10000000000LL) % 100000];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 1; i < 100000; i++) dtab[i] = dtab[i / 10] + i % 10;
    int T;
    if (!(cin >> T)) return 0;
    vector<int> queries(T);
    long long maxN = 0;
    for (int i = 0; i < T; i++) { cin >> queries[i]; maxN = max(maxN, (long long)queries[i]); }
    vector<int> rivers[3];
    long long cur[3] = {1, 3, 9};
    long long genLimit = -1;
    auto extendTo = [&](long long lim) {
        if (lim <= genLimit) return;
        for (int r = 0; r < 3; r++) {
            while (cur[r] <= lim) {
                rivers[r].push_back((int)cur[r]);
                cur[r] += dsum(cur[r]);
            }
        }
        genLimit = lim;
    };
    extendTo(maxN + 300000);
    for (int qi = 0; qi < T; qi++) {
        long long x = queries[qi];
        while (true) {
            if (x > genLimit) extendTo(x + 1000000);
            int hit = 0;
            for (int r = 0; r < 3; r++) {
                if (binary_search(rivers[r].begin(), rivers[r].end(), (int)x)) { hit = r; break; }
            }
            if (hit != -1 && (hit == 0 || hit == 1 || hit == 2)) {
                // verify actual hit
                bool found = binary_search(rivers[hit].begin(), rivers[hit].end(), (int)x);
                if (found) {
                    int base = hit == 0 ? 1 : (hit == 1 ? 3 : 9);
                    cout << base << ' ' << x << '\n';
                    break;
                }
            }
            x += dsum(x);
        }
    }
    return 0;
}
