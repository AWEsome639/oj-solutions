#include <bits/stdc++.h>
using namespace std;

struct Root {
    long long num, den; // den > 0
};

bool cmp(const Root& x, const Root& y) {
    return x.num * y.den < y.num * x.den;
}

int n;
vector<long long> A, B;

struct BIT {
    int n;
    vector<long long> w;
    vector<double> s;
    BIT(int n) : n(n), w(n + 1, 0), s(n + 1, 0.0) {}
    void add(int i, long long weight, double val) {
        for (; i <= n; i += i & -i) { w[i] += weight; s[i] += val; }
    }
    long long sumW(int i) {
        long long r = 0;
        for (; i > 0; i -= i & -i) r += w[i];
        return r;
    }
    double sumS(int i) {
        double r = 0;
        for (; i > 0; i -= i & -i) r += s[i];
        return r;
    }
    // smallest idx with cumulative weight >= need
    int kth(long long need) {
        int idx = 0; long long acc = 0;
        for (int bit = 1 << 20; bit > 0; bit >>= 1) {
            if (idx + bit <= n && acc + w[idx + bit] < need) {
                idx += bit; acc += w[idx];
            }
        }
        return idx + 1;
    }
};

int main() {
    scanf("%d", &n);
    A.resize(n); B.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld", &A[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &B[i]);

    vector<Root> roots(n);
    vector<double> rval(n);
    vector<int> active(n, 0);
    double baseline = 0.0;
    for (int i = 0; i < n; i++) {
        if (A[i] == 0) {
            baseline += fabs((double)B[i]);
        } else {
            active[i] = 1;
            long long num = -B[i], den = A[i];
            if (den < 0) { num = -num; den = -den; }
            roots[i] = {num, den};
            rval[i] = (double)num / (double)den;
        }
    }
    vector<Root> uniq;
    for (int i = 0; i < n; i++) if (active[i]) uniq.push_back(roots[i]);
    sort(uniq.begin(), uniq.end(), cmp);
    uniq.erase(unique(uniq.begin(), uniq.end(), [](const Root& x, const Root& y) {
        return x.num * y.den == y.num * x.den;
    }), uniq.end());

    int m = (int)uniq.size();
    BIT bit(m);
    long long totalW = 0;
    double totalS = 0.0;

    auto rankOf = [&](const Root& r) {
        int lo = 1, hi = m;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (cmp(uniq[mid - 1], r)) lo = mid + 1; else hi = mid;
        }
        return lo;
    };

    for (int i = 0; i < n; i++) {
        if (!active[i]) {
            printf("%.5f\n", baseline);
            continue;
        }
        int rk = rankOf(roots[i]);
        long long w = llabs(A[i]);
        bit.add(rk, w, rval[i] * w);
        totalW += w; totalS += rval[i] * w;
        long long need = (totalW + 1) / 2;
        int med = bit.kth(need);
        double medv = (double)uniq[med - 1].num / (double)uniq[med - 1].den;
        long long wl = bit.sumW(med);
        double sl = bit.sumS(med);
        long long wr = totalW - wl;
        double sr = totalS - sl;
        double dev = medv * wl - sl + sr - medv * wr;
        printf("%.5f\n", dev + baseline);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
