#include <bits/stdc++.h>
using namespace std;

int n, m;

struct Fenwick {
    int N;
    vector<long long> t;
    Fenwick(int n) : N(n), t(n + 2, 0) {}
    void add(int i, long long v) {
        for (; i <= N; i += i & -i) t[i] += v;
    }
    long long sum(int i) {
        long long r = 0;
        for (; i > 0; i -= i & -i) r += t[i];
        return r;
    }
};

Fenwick C1(1), C2(1), M1(1), M2(1);

void rangeAddLine(int L, int R, long long alpha, long long beta) {
    if (L > R) return;
    // beta constant: standard range-add range-sum
    C1.add(L, beta); C1.add(R + 1, -beta);
    C2.add(L, beta * (L - 1)); C2.add(R + 1, -beta * R);
    // alpha: diff dm[k], weight (k-1)*k
    M1.add(L, alpha); M1.add(R + 1, -alpha);
    M2.add(L, alpha * (long long)(L - 1) * L);
    M2.add(R + 1, -alpha * (long long)R * (R + 1));
}

long long prefixSum(int x) {
    if (x <= 0) return 0;
    long long sumC = C1.sum(x) * x - C2.sum(x);
    long long sM = M1.sum(x);
    long long wM = M2.sum(x);
    long long sumM = sM * x * (x + 1) / 2 - wM / 2;
    return sumM + sumC;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    C1 = Fenwick(n); C2 = Fenwick(n); M1 = Fenwick(n); M2 = Fenwick(n);

    map<int, pair<long long, long long>> active;

    while (m--) {
        char op;
        cin >> op;
        if (op == 'P') {
            int x; long long s, a;
            cin >> x >> s >> a;
            active[x] = {s, a};
            long long d = s / a;
            int L = max(1LL, x - d);
            int R = min((long long)n, x + d);
            if (L <= x - 1) rangeAddLine(L, x - 1, a, s - a * x);
            if (x <= R) rangeAddLine(x, R, -a, s + a * x);
        } else if (op == 'U') {
            int x;
            cin >> x;
            auto it = active.find(x);
            long long s = it->second.first, a = it->second.second;
            active.erase(it);
            long long d = s / a;
            int L = max(1LL, x - d);
            int R = min((long long)n, x + d);
            if (L <= x - 1) rangeAddLine(L, x - 1, -a, -(s - a * x));
            if (x <= R) rangeAddLine(x, R, a, -(s + a * x));
        } else {
            int l, r;
            cin >> l >> r;
            long long total = prefixSum(r) - prefixSum(l - 1);
            long long len = r - l + 1;
            long long ans = total / len;
            cout << ans << "\n";
        }
    }
    return 0;
}
// Time: O((n + m) log n), Memory: O(n)
