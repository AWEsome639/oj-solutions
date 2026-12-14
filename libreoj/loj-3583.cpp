#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
int N, K;
vector<ll> A;
vector<ll> bit1, bit2;

void add(vector<ll>& bit, int i, ll v) {
    for (; i <= N; i += i & -i) bit[i] += v;
}
ll query(vector<ll>& bit, int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}
ll range(vector<ll>& bit, int l, int r) {
    if (l > r) return 0;
    return query(bit, r) - query(bit, l - 1);
}

void pointUpdate(int i, ll oldv, ll newv) {
    add(bit1, i, newv - oldv);
    add(bit2, i, (newv - oldv) * i);
}

int main() {
    scanf("%d %d", &N, &K);
    A.assign(N + 1, 0);
    bit1.assign(N + 1, 0);
    bit2.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        scanf("%lld", &A[i]);
        add(bit1, i, A[i]);
        add(bit2, i, A[i] * i);
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            vector<int> idx(K);
            for (int j = 0; j < K; j++) scanf("%d", &idx[j]);
            ll oldFirst = A[idx[0]];
            for (int j = 0; j + 1 < K; j++) {
                int i = idx[j], ni = idx[j + 1];
                pointUpdate(i, A[i], A[ni]);
                A[i] = A[ni];
            }
            int last = idx[K - 1];
            pointUpdate(last, A[last], oldFirst);
            A[last] = oldFirst;
        } else {
            int L, R, m;
            scanf("%d %d %d", &L, &R, &m);
            int len = R - L + 1;
            int h = min(m, len - m + 1);
            ll ans = 0;
            int p = L + h - 1;
            int q = R - h + 1;
            int riseR, flatL, flatR, fallL;
            if (p < q) {
                riseR = p; flatL = p + 1; flatR = q - 1; fallL = q;
            } else {
                riseR = q - 1; flatL = q; flatR = p; fallL = p + 1;
            }
            ll s1 = range(bit1, L, riseR);
            ll t1 = range(bit2, L, riseR);
            ans += t1 - (ll)(L - 1) * s1;
            ans += (ll)h * range(bit1, flatL, flatR);
            ll s2 = range(bit1, fallL, R);
            ll t2 = range(bit2, fallL, R);
            ans += (ll)(R + 1) * s2 - t2;
            printf("%lld\n", ans);
        }
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N)
