#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        scanf("%d", &qs[i]);
        if (qs[i] > maxN) maxN = qs[i];
    }
    vector<int> a(maxN + 1, 0);
    if (maxN >= 1) a[1] = 1;
    long long b = 2 % MOD;
    for (int n = 2; n <= maxN; ++n) {
        a[n] = (long long)a[n - 1] * b % MOD;
        b += a[n];
        if (b >= MOD) b -= MOD;
    }
    string out;
    char buf[16];
    for (int i = 0; i < T; ++i) {
        int v = a[qs[i]];
        int pos = 0;
        if (v == 0) buf[pos++] = '0';
        while (v > 0) { buf[pos++] = char('0' + v % 10); v /= 10; }
        while (pos > 0) out.push_back(buf[--pos]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
