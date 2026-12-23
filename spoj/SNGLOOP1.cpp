#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 3);
    while (T--) {
        long long n, m;
        scanf("%lld %lld", &n, &m);
        long long d = m - n;
        int r = (int)(d % 4);
        int ans = (r == 0) ? 1 : (r == 1 ? 3 : (r == 2 ? 9 : 7));
        out += char('0' + ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
