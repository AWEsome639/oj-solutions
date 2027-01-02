#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) { long long x; scanf("%lld", &x); A[i] = x + i + 1; }
    for (int i = 0; i < N; i++) { long long x; scanf("%lld", &x); B[i] = x + i + 1; }
    vector<long long> u = A, v = B;
    sort(u.begin(), u.end());
    sort(v.begin(), v.end());
    if (u != v) { printf("-1\n"); return 0; }
    unordered_map<long long, vector<int>> pos;
    pos.reserve((size_t)N * 2 + 10);
    for (int i = 0; i < N; i++) pos[A[i]].push_back(i);
    unordered_map<long long, int> ptr;
    ptr.reserve((size_t)N * 2 + 10);
    vector<int> p(N);
    for (int j = 0; j < N; j++) {
        int k = ptr[B[j]]++;
        p[j] = pos[B[j]][k];
    }
    vector<int> bit(N + 1, 0);
    long long inv = 0;
    for (int j = N - 1; j >= 0; j--) {
        int s = 0;
        for (int i = p[j]; i > 0; i -= i & -i) s += bit[i];
        inv += s;
        for (int i = p[j] + 1; i <= N; i += i & -i) bit[i]++;
    }
    printf("%lld\n", inv);
    return 0;
}
