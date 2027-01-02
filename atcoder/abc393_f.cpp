#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) scanf("%lld", &A[i]);
    vector<long long> vals = A;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();
    vector<long long> Rq(Q), Xq(Q);
    for (int i = 0; i < Q; i++) scanf("%lld %lld", &Rq[i], &Xq[i]);
    vector<int> qorder(Q);
    for (int i = 0; i < Q; i++) qorder[i] = i;
    sort(qorder.begin(), qorder.end(), [&](int a, int b) { return Rq[a] < Rq[b]; });
    vector<int> bit(K + 1, 0);         /* prefix max */
    vector<int> ans(Q, 0);
    int cur = 0;
    for (int qi = 0; qi < Q; qi++) {
        int id = qorder[qi];
        while (cur < (int)Rq[id]) {
            int pos = (int)(lower_bound(vals.begin(), vals.end(), A[cur]) - vals.begin()) + 1;
            int m = 0;
            for (int p = pos - 1; p > 0; p -= p & (-p)) m = max(m, bit[p]);
            int dp = m + 1;
            for (int p = pos; p <= K; p += p & (-p)) bit[p] = max(bit[p], dp);
            cur++;
        }
        int xp = (int)(upper_bound(vals.begin(), vals.end(), Xq[id]) - vals.begin());  /* count <= X */
        int m = 0;
        for (int p = xp; p > 0; p -= p & (-p)) m = max(m, bit[p]);
        ans[id] = m;
    }
    for (int i = 0; i < Q; i++) printf("%d\n", ans[i]);
    return 0;
}
