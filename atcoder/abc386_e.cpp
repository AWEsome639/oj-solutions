#include <bits/stdc++.h>
using namespace std;
static int N, M;
static long long A[200005];
static long long totalXor, best;
static int comp;
static void dfs(int idx, int left, long long acc) {
    if (left == 0) { long long v = comp ? (totalXor ^ acc) : acc; if (v > best) best = v; return; }
    for (int i = idx; i + left <= N; i++) dfs(i + 1, left - 1, acc ^ A[i]);
}
int main() {
    int K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    totalXor = 0;
    for (int i = 0; i < N; i++) { scanf("%lld", &A[i]); totalXor ^= A[i]; }
    comp = 0; M = K;
    if (K > N - K) { comp = 1; M = N - K; }
    best = -1;
    if (M == 0) best = totalXor;
    else dfs(0, M, 0LL);
    printf("%lld\n", best);
    return 0;
}
