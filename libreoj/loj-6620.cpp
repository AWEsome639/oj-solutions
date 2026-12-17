#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

struct Root { ll num, den; }; // den > 0

static bool rootLess(const Root& x, const Root& y) {
    return x.num * y.den < y.num * x.den;
}
static bool rootEq(const Root& x, const Root& y) {
    return x.num * y.den == y.num * x.den;
}

struct BIT {
    int n;
    vector<ll> w, s; // w: 权重和；s: sum(w_i * r_i) = sum num_i（精确整数）
    BIT(int n) : n(n), w(n + 1, 0), s(n + 1, 0) {}
    void add(int i, ll dw, ll ds) {
        for (; i <= n; i += i & -i) { w[i] += dw; s[i] += ds; }
    }
    void prefix(int i, ll &sw, ll &ss) const {
        sw = 0; ss = 0;
        for (; i > 0; i -= i & -i) { sw += w[i]; ss += s[i]; }
    }
    int kth(ll need) const { // 最小 idx 使前缀权重 >= need
        int idx = 0; ll acc = 0;
        int bit = 1;
        while ((bit << 1) <= n) bit <<= 1;
        for (; bit > 0; bit >>= 1) {
            if (idx + bit <= n && acc + w[idx + bit] < need) {
                idx += bit; acc += w[idx];
            }
        }
        return idx + 1;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> A(n), B(n);
    for (int i = 0; i < n; i++) scanf("%lld", &A[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &B[i]);

    vector<Root> roots(n);
    vector<char> active(n, 0);
    ll baseCur = 0; // 只累计前 i 项中 a_j==0 的常数项 |b_j|
    for (int i = 0; i < n; i++) {
        if (A[i] == 0) {
            // 常数项在输出循环里按前缀逐步累加
        } else {
            active[i] = 1;
            ll num = -B[i], den = A[i];
            if (den < 0) { num = -num; den = -den; }
            roots[i].num = num; roots[i].den = den;
            // |a_i x + b_i| = |a_i| * |x - num/den|，权重 = den
        }
    }
    vector<Root> uniq;
    uniq.reserve(n);
    for (int i = 0; i < n; i++) if (active[i]) uniq.push_back(roots[i]);
    sort(uniq.begin(), uniq.end(), rootLess);
    uniq.erase(unique(uniq.begin(), uniq.end(), rootEq), uniq.end());
    int m = (int)uniq.size();

    BIT bit(m);
    ll totalW = 0, totalN = 0;

    string out;
    out.reserve((size_t)n * 26);
    char buf[64];
    long double lastDev = 0.0L; // 当前前缀里所有 a_j!=0 项的最小值（无常数项）
    for (int i = 0; i < n; i++) {
        if (!active[i]) {
            baseCur += B[i] >= 0 ? B[i] : -B[i];
            long double v = lastDev + (long double)baseCur;
            int len = snprintf(buf, sizeof(buf), "%.10Lf\n", v);
            out.append(buf, len);
            continue;
        }
        int rk = (int)(lower_bound(uniq.begin(), uniq.end(), roots[i], rootLess) - uniq.begin()) + 1;
        ll w = roots[i].den; // = |A[i]|
        bit.add(rk, w, roots[i].num);
        totalW += w; totalN += roots[i].num;
        ll need = (totalW + 1) / 2;
        int med = bit.kth(need);
        ll Mnum = uniq[med - 1].num, Mden = uniq[med - 1].den;
        ll Wl, Nl;
        bit.prefix(med, Wl, Nl);
        // 分子 = sum_i |a_i * Mnum + b_i * Mden| + baseline * Mden
        //      = Mnum*(Wl - Wr) + Mden*(Nr - Nl) + baseline*Mden
        i128 numer = (i128)Mnum * (2 * (i128)Wl - totalW)
                   + (i128)Mden * (totalN - 2 * (i128)Nl);
        lastDev = (long double)numer / (long double)Mden;
        long double v = lastDev + (long double)baseCur;
        int len = snprintf(buf, sizeof(buf), "%.10Lf\n", v);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O(n log n), Memory: O(n), 全程整数精确计算
