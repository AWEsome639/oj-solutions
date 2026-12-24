#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const int MAXV = 1000000;
    string out;
    vector<ll> bit;
    while (T--) {
        int N;
        scanf("%d", &N);
        bit.assign(MAXV + 2, 0);
        auto add = [&](int idx, ll v) {
            for (int i = idx + 1; i <= MAXV + 1; i += i & -i) bit[i] += v;
        };
        auto query = [&](int idx) { // sum of values at indices [0..idx]
            ll s = 0;
            for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i];
            return s;
        };
        ll ans = 0;
        for (int i = 0; i < N; ++i) {
            int x;
            scanf("%d", &x);
            if (x > 0) ans += query(x - 1);
            add(x, x);
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
