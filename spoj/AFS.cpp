#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qn(T);
    int maxN = 1;
    for (int i = 0; i < T; i++) {
        scanf("%d", &qn[i]);
        if (qn[i] > maxN) maxN = qn[i];
    }
    vector<long long> f(maxN + 1, 0);
    for (int d = 1; d + d <= maxN; d++) {
        for (int m = d + d; m <= maxN; m += d) f[m] += d;
    }
    vector<long long> a(maxN + 1, 0);
    for (int n = 2; n <= maxN; n++) a[n] = a[n - 1] + f[n];
    string out;
    out.reserve((size_t)T * 14);
    for (int i = 0; i < T; i++) {
        out += to_string(a[qn[i]]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
