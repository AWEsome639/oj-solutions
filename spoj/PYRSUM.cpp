#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct BIT {
    int n;
    vector<ll> t;
    BIT() {}
    void init(int n_) { n = n_; t.assign(n + 1, 0); }
    void add(int i, ll v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};
static inline ll tri(ll x) { return x * (x + 1) / 2; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const int MAXC = 1000005;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        BIT ba, bb, bc;
        ba.init(MAXC + 2); bb.init(MAXC + 2); bc.init(MAXC + 2);
        auto event = [&](int pos, ll da, ll db) {
            if (pos > MAXC) return;
            ba.add(pos, da);
            bb.add(pos, db);
            bc.add(pos, da * tri((ll)pos - 1) + db * (ll)pos);
        };
        auto addLinear = [&](int l, int r, ll a, ll b) {
            if (l > r) return;
            event(l, a, b);
            event(r + 1, -a, -b);
        };
        auto prefixSum = [&](int x) -> ll {
            if (x <= 0) return 0;
            if (x > MAXC) x = MAXC;
            ll A = ba.sum(x), B = bb.sum(x), C = bc.sum(x);
            return tri((ll)x) * A + ((ll)x + 1) * B - C;
        };
        for (int q = 0; q < N; ++q) {
            char op[16];
            int a, b;
            scanf("%s %d %d", op, &a, &b);
            if (op[0] == 'b') {
                int c = a, w = b;
                int H = (w + 1) / 2;
                int L = c - H + 1, RR = c + H - 1;
                // left half [L,c]: pos + (1-L)
                addLinear(L, c, 1, 1 - L);
                // right half [c+1, RR]: -pos + (RR+1)
                addLinear(c + 1, RR, -1, RR + 1);
            } else {
                int l = a, r = b;
                ll ans = prefixSum(r) - prefixSum(l - 1);
                out += to_string(ans);
                out.push_back('\n');
            }
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
