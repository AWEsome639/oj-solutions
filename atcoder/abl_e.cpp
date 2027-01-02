#include <cstdio>
#include <vector>
const long long MOD = 998244353LL;
int N, Q;
std::vector<long long> val, pw, ones;
std::vector<long long> lazy;
std::vector<int> seglen;
void build(int node, int l, int r) {
    lazy[node] = -1;
    seglen[node] = r - l + 1;
    val[node] = ones[seglen[node]];
    if (l == r) return;
    int m = (l + r) / 2;
    build(2 * node, l, m);
    build(2 * node + 1, m + 1, r);
}
void applySet(int node, long long d) {
    val[node] = d % MOD * ones[seglen[node]] % MOD;
    lazy[node] = d;
}
void push(int node) {
    if (lazy[node] >= 0) {
        applySet(2 * node, lazy[node]);
        applySet(2 * node + 1, lazy[node]);
        lazy[node] = -1;
    }
}
void update(int node, int l, int r, int ql, int qr, long long d) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { applySet(node, d); return; }
    push(node);
    int m = (l + r) / 2;
    update(2 * node, l, m, ql, qr, d);
    update(2 * node + 1, m + 1, r, ql, qr, d);
    val[node] = (val[2 * node] * pw[seglen[2 * node + 1]] + val[2 * node + 1]) % MOD;
}
int main() {
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    pw.assign(N + 2, 1);
    ones.assign(N + 2, 0);
    for (int i = 1; i <= N + 1; i++) pw[i] = pw[i - 1] * 10 % MOD;
    for (int i = 1; i <= N + 1; i++) ones[i] = (ones[i - 1] * 10 + 1) % MOD;
    val.assign(4 * (N + 2), 0);
    lazy.assign(4 * (N + 2), -1);
    seglen.assign(4 * (N + 2), 0);
    build(1, 1, N);
    for (int i = 0; i < Q; i++) {
        int L, R;
        long long D;
        scanf("%d %d %lld", &L, &R, &D);
        update(1, 1, N, L, R, D);
        printf("%lld\n", val[1]);
    }
    return 0;
}
