#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll MOD = 1000000007LL;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::vector<int> head(N, -1), nxtEdge(N, -1);
    std::vector<int> par(N, -1);
    for (int i = 1; i < N; i++) {
        int p; scanf("%d", &p);
        par[i] = p;
        nxtEdge[i] = head[p];
        head[p] = i;
    }
    std::vector<ll> fruit(N);
    for (int i = 0; i < N; i++) scanf("%lld", &fruit[i]);

    /* iterative preorder */
    std::vector<int> order; order.reserve(N);
    std::vector<int> st; st.reserve(N);
    st.push_back(0);
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for (int e = head[v]; e != -1; e = nxtEdge[e]) st.push_back(e);
    }
    std::vector<int> tin(N), sz(N, 1);
    for (int i = 0; i < N; i++) tin[order[i]] = i;
    for (int i = N - 1; i >= 0; i--) {
        int v = order[i];
        if (par[v] >= 0) sz[par[v]] += sz[v];
    }

    /* coordinate compress fruits */
    std::vector<ll> vals = fruit;
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    std::vector<int> fid(N);
    for (int i = 0; i < N; i++)
        fid[i] = (int)(std::lower_bound(vals.begin(), vals.end(), fruit[i]) - vals.begin());

    /* queries sorted by right endpoint */
    std::vector<int> qidx(N);
    for (int i = 0; i < N; i++) qidx[i] = i;
    std::vector<int> qr(N);
    for (int i = 0; i < N; i++) qr[i] = tin[i] + sz[i] - 1;
    std::sort(qidx.begin(), qidx.end(), [&](int a, int b) { return qr[a] < qr[b]; });

    std::vector<int> bit(N + 1, 0);
    std::vector<int> last(vals.size(), -1);
    std::vector<int> ans(N, 0);
    int ptr = 0;
    for (int pos = 0; pos < N; pos++) {
        int v = order[pos];
        int f = fid[v];
        if (last[f] >= 0) {
            for (int p = last[f] + 1; p <= N; p += p & -p) bit[p]--;
        }
        for (int p = pos + 1; p <= N; p += p & -p) bit[p]++;
        last[f] = pos;
        while (ptr < N && qr[qidx[ptr]] == pos) {
            int node = qidx[ptr];
            int l = tin[node], r = qr[node];
            int s = 0;
            for (int p = r + 1; p > 0; p -= p & -p) s += bit[p];
            for (int p = l; p > 0; p -= p & -p) s -= bit[p];
            ans[node] = s;
            ptr++;
        }
    }

    ll prod = 1;
    for (int i = 0; i < N; i++) prod = prod * (ans[i] % MOD) % MOD;
    printf("%lld\n", prod);
    return 0;
}
