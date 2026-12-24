#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n, m;
        long long D;
        scanf("%d %d %lld", &n, &m, &D);
        long long capacity = 0;
        for (int i = 0; i < n; ++i) {
            long long H;
            scanf("%lld", &H);
            capacity += (H - 1) / D;
        }
        out += (capacity >= m ? "YES\n" : "NO\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
