#include <bits/stdc++.h>
using namespace std;
int N;
vector<long long> A;
static long long solve(int l, int r, long long base) {
    if (l >= r) return 0;
    long long mn = A[l];
    for (int i = l + 1; i < r; ++i) if (A[i] < mn) mn = A[i];
    long long cost = mn - base;
    int i = l;
    while (i < r) {
        if (A[i] == mn) { ++i; continue; }
        int j = i;
        while (j < r && A[j] > mn) ++j;
        cost += solve(i, j, mn);
        i = j;
    }
    return min((long long)(r - l), cost);
}
int main() {
    if (scanf("%d", &N) != 1) return 0;
    A.resize(N);
    for (int i = 0; i < N; ++i) scanf("%lld", &A[i]);
    printf("%lld\n", solve(0, N, 0));
    return 0;
}
