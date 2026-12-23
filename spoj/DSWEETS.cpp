#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        long long n;
        int m;
        scanf("%lld %d", &n, &m);
        vector<int> marks(m);
        long long sum = 0;
        bool allZero = true;
        int zeroCount = 0;
        for (int i = 0; i < m; ++i) {
            scanf("%d", &marks[i]);
            sum += marks[i];
            if (marks[i] != 0) allZero = false;
            else ++zeroCount;
        }
        bool ok = false;
        if (n > 0) {
            if (allZero) {
                ok = (n >= (long long)m);
            } else if (zeroCount == 0) {
                ok = true;
                for (int i = 0; i < m; ++i) {
                    long long prod = n * (long long)marks[i];
                    if (prod % sum != 0) { ok = false; break; }
                }
            }
        }
        out += ok ? "YES\n" : "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
