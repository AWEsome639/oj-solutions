#include <bits/stdc++.h>
using namespace std;

int n, m, q;
vector<long long> A, B;

struct Stat {
    long long maxPos, minPos, maxNeg, minNeg;
    bool hasZero;
};

Stat combine(const Stat& x, const Stat& y) {
    Stat r;
    r.maxPos = max(x.maxPos, y.maxPos);
    r.minPos = min(x.minPos, y.minPos);
    r.maxNeg = max(x.maxNeg, y.maxNeg);
    r.minNeg = min(x.minNeg, y.minNeg);
    r.hasZero = x.hasZero || y.hasZero;
    return r;
}

vector<vector<Stat>> tA, tB;

void build(const vector<long long>& a, vector<vector<Stat>>& t) {
    int len = a.size();
    int K = 0;
    while ((1 << K) <= len) K++;
    t.assign(K, vector<Stat>(len));
    for (int i = 0; i < len; i++) {
        Stat s;
        s.maxPos = (a[i] > 0 ? a[i] : LLONG_MIN);
        s.minPos = (a[i] > 0 ? a[i] : LLONG_MAX);
        s.maxNeg = (a[i] < 0 ? a[i] : LLONG_MIN);
        s.minNeg = (a[i] < 0 ? a[i] : LLONG_MAX);
        s.hasZero = (a[i] == 0);
        t[0][i] = s;
    }
    for (int k = 1; k < K; k++) {
        for (int i = 0; i + (1 << k) <= len; i++) {
            t[k][i] = combine(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        }
    }
}

int log2int(int x) {
    int k = 0;
    while ((1 << (k + 1)) <= x) k++;
    return k;
}

Stat query(vector<vector<Stat>>& t, int l, int r) {
    int k = log2int(r - l + 1);
    return combine(t[k][l], t[k][r - (1 << k) + 1]);
}

int main() {
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    scanf("%d %d %d", &n, &m, &q);
    A.resize(n); B.resize(m);
    for (int i = 0; i < n; i++) scanf("%lld", &A[i]);
    for (int i = 0; i < m; i++) scanf("%lld", &B[i]);
    build(A, tA);
    build(B, tB);
    while (q--) {
        int l1, r1, l2, r2;
        scanf("%d %d %d %d", &l1, &r1, &l2, &r2);
        Stat sa = query(tA, l1 - 1, r1 - 1);
        Stat sb = query(tB, l2 - 1, r2 - 1);
        // true min / max of B in [l2, r2]: sentinels only mean "no such sign",
        // never multiply them as if they were values (would overflow).
        long long minB, maxB;
        if (sb.minNeg != LLONG_MAX) minB = sb.minNeg;
        else if (sb.hasZero) minB = 0;
        else minB = sb.minPos;
        if (sb.maxPos != LLONG_MIN) maxB = sb.maxPos;
        else if (sb.hasZero) maxB = 0;
        else maxB = sb.maxNeg;
        long long ans = LLONG_MIN;
        if (sa.hasZero) ans = max(ans, 0LL);
        if (sa.maxPos != LLONG_MIN) {
            // a > 0: Q picks minB, so score a*minB; L maximizes over a > 0.
            long long a = (minB >= 0 ? sa.maxPos : sa.minPos);
            ans = max(ans, a * minB);
        }
        if (sa.maxNeg != LLONG_MIN) {
            // a < 0: Q picks maxB, so score a*maxB; L maximizes over a < 0.
            long long a = (maxB >= 0 ? sa.maxNeg : sa.minNeg);
            ans = max(ans, a * maxB);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
