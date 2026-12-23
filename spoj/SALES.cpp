#include <bits/stdc++.h>
using namespace std;
static int B, S;
static vector<int> seg; // flattened: node * (B+1) + b
static inline void pull(int node) {
    int *dst = &seg[node * S];
    const int *A = &seg[(node << 1) * S];
    const int *C = &seg[(node << 1 | 1) * S];
    for (int b = 0; b <= B; ++b) {
        int best = 0;
        for (int x = 0; x <= b; ++x) {
            int v = A[x] + C[b - x];
            if (v > best) best = v;
        }
        dst[b] = best;
    }
}
static inline void mergeInto(int *acc, const int *node) {
    static int tmp[51];
    for (int b = 0; b <= B; ++b) {
        int best = 0;
        for (int x = 0; x <= b; ++x) {
            int v = acc[x] + node[b - x];
            if (v > best) best = v;
        }
        tmp[b] = best;
    }
    memcpy(acc, tmp, (B + 1) * sizeof(int));
}
int main() {
    int N, D;
    if (scanf("%d %d %d", &B, &N, &D) != 3) return 0;
    S = B + 1;
    vector<int> cost(N + 1), val(N + 1);
    for (int i = 1; i <= N; ++i) scanf("%d %d", &cost[i], &val[i]);
    int base = 1;
    while (base < N) base <<= 1;
    seg.assign((size_t)2 * base * S, 0);
    auto setLeaf = [&](int pos, int c, int v) {
        int *p = &seg[(base + pos - 1) * S];
        for (int b = 0; b <= B; ++b) p[b] = (b >= c ? v : 0);
    };
    for (int i = 1; i <= N; ++i) setLeaf(i, cost[i], val[i]);
    for (int i = N + 1; i <= base; ++i) {
        int *p = &seg[(base + i - 1) * S];
        for (int b = 0; b <= B; ++b) p[b] = 0;
    }
    for (int node = base - 1; node >= 1; --node) pull(node);
    static int acc[51], rightAcc[51];
    string out;
    for (int day = 0; day < D; ++day) {
        int ai, bi, xi, yi;
        scanf("%d %d %d %d", &ai, &bi, &xi, &yi);
        cost[ai] = bi;
        int node = base + ai - 1;
        int *p = &seg[node * S];
        for (int b = 0; b <= B; ++b) p[b] = (b >= bi ? val[ai] : 0);
        node >>= 1;
        while (node >= 1) { pull(node); node >>= 1; }
        int l = base + xi - 1, r = base + yi - 1;
        for (int b = 0; b <= B; ++b) { acc[b] = 0; rightAcc[b] = 0; }
        while (l <= r) {
            if (l & 1) { mergeInto(acc, &seg[l * S]); ++l; }
            if (!(r & 1)) { mergeInto(rightAcc, &seg[r * S]); --r; }
            l >>= 1; r >>= 1;
        }
        // acc and rightAcc are both "at most budget" DPs; merging them is symmetric
        mergeInto(acc, rightAcc);
        out += to_string(acc[B]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
