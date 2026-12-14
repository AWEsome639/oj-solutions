#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> a;
vector<vector<int>> divs;
vector<int> freq;
vector<int> g; // g[d] = number of values whose frequency is divisible by d

struct Query { int l, r, k, id; };

void change(int v, int delta) {
    int old = freq[v];
    for (int d : divs[old]) g[d]--;
    freq[v] += delta;
    int nw = freq[v];
    for (int d : divs[nw]) g[d]++;
}

int main() {
    scanf("%d %d", &n, &m);
    a.resize(n + 1);
    freq.assign(n + 1, 0);
    g.assign(n + 1, 0);
    divs.resize(n + 1);
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i) divs[j].push_back(i);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    vector<Query> qs(m);
    int B = max(1, (int)(n / sqrt(m)));
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &qs[i].l, &qs[i].r, &qs[i].k);
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [&](const Query &x, const Query &y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return (bx & 1) ? x.r > y.r : x.r < y.r;
    });

    vector<long long> ans(m, 0);
    int L = 1, R = 0;
    for (auto &q : qs) {
        while (L > q.l) change(a[--L], 1);
        while (R < q.r) change(a[++R], 1);
        while (L < q.l) change(a[L++], -1);
        while (R > q.r) change(a[R--], -1);
        // factor k into distinct primes
        vector<int> pr;
        int x = q.k;
        for (int p = 2; (long long)p * p <= x; p++) {
            if (x % p == 0) {
                pr.push_back(p);
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) pr.push_back(x);
        int sz = (int)pr.size();
        long long res = 0;
        for (int mask = 0; mask < (1 << sz); mask++) {
            int d = 1, mu = 1;
            for (int i = 0; i < sz; i++) if (mask >> i & 1) { d *= pr[i]; mu = -mu; }
            res += (long long)mu * g[d];
        }
        ans[q.id] = res;
    }
    for (int i = 0; i < m; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O((n+m) sqrt(n) * d(n) + m * 2^omega(k)), Memory: O(n)
