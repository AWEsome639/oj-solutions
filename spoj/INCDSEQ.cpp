#include <bits/stdc++.h>
using namespace std;

const int MOD = 5000000;
const int MAXN = 10005;
const int MAXK = 55;

int N, K;
int S[MAXN];
int comp[MAXN];
int M;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick() {}
    Fenwick(int n_) { init(n_); }
    void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }
    void add(int idx, int val) {
        val %= MOD;
        if (val < 0) val += MOD;
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
            if (bit[idx] >= MOD) bit[idx] -= MOD;
        }
    }
    int sum(int idx) {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
            if (res >= MOD) res -= MOD;
        }
        return res;
    }
};

Fenwick BIT[MAXK];
int dp[MAXK][MAXN];

int main() {
    scanf("%d %d", &N, &K);
    for (int i = 0; i < N; i++) scanf("%d", &S[i]);

    // coordinate compression
    vector<int> vals(S, S + N);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    M = (int)vals.size();
    for (int i = 0; i < N; i++) {
        comp[i] = (int)(lower_bound(vals.begin(), vals.end(), S[i]) - vals.begin()) + 1;
    }

    for (int k = 1; k <= K; k++) BIT[k].init(M);
    memset(dp, 0, sizeof(dp));

    for (int i = 0; i < N; i++) {
        int r = comp[i];
        int newk[MAXK];
        newk[1] = 1;
        for (int k = 2; k <= K; k++) {
            newk[k] = BIT[k - 1].sum(r - 1);
        }
        for (int k = 1; k <= K; k++) {
            int old = dp[k][r];
            int nd = newk[k];
            int diff = nd - old;
            diff %= MOD;
            if (diff < 0) diff += MOD;
            dp[k][r] = nd;
            BIT[k].add(r, diff);
        }
    }

    int ans = BIT[K].sum(M);
    printf("%d\n", ans);
    return 0;
}
