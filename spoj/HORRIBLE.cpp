#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Fenwick {
    int n;
    vector<ll> b1, b2;
    Fenwick(int n) : n(n), b1(n + 2, 0), b2(n + 2, 0) {}
    void add(vector<ll> &b, int i, ll v) {
        for (; i <= n; i += i & -i) b[i] += v;
    }
    ll sum(const vector<ll> &b, int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += b[i];
        return s;
    }
    void rangeAdd(int l, int r, ll v) {
        add(b1, l, v); if (r + 1 <= n) add(b1, r + 1, -v);
        add(b2, l, v * (l - 1)); if (r + 1 <= n) add(b2, r + 1, -v * r);
    }
    ll prefixSum(int x) const { return sum(b1, x) * (ll)x - sum(b2, x); }
    ll rangeSum(int l, int r) const { return prefixSum(r) - prefixSum(l - 1); }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, C;
        scanf("%d %d", &N, &C);
        Fenwick fw(N);
        for (int i = 0; i < C; ++i) {
            int type, p, q;
            scanf("%d %d %d", &type, &p, &q);
            if (type == 0) {
                long long v;
                scanf("%lld", &v);
                fw.rangeAdd(p, q, v);
            } else {
                out += to_string(fw.rangeSum(p, q));
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
