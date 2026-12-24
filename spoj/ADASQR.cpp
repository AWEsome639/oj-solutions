#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    int M = N - K + 1;
    vector<ull> colMin((size_t)M * N);
    vector<ull> row(N);
    vector<int> dq(N);
    for (int i = 0; i < N; ++i) {
        ull x0, a, b, c;
        scanf("%llu %llu %llu %llu", &x0, &a, &b, &c);
        ull x = x0;
        row[0] = x;
        for (int j = 1; j < N; ++j) {
            x = (ull)(((u128)x * a + b) % c);
            row[j] = x;
        }
        int head = 0, tail = 0;
        for (int j = 0; j < N; ++j) {
            while (head < tail && row[dq[tail - 1]] >= row[j]) --tail;
            dq[tail++] = j;
            if (dq[head] <= j - K) ++head;
            if (j >= K - 1) {
                int col = j - K + 1;
                colMin[(size_t)col * N + i] = row[dq[head]];
            }
        }
    }
    const long long MOD = 1000000007LL;
    long long sum = 0;
    vector<int> dqi(N);
    for (int col = 0; col < M; ++col) {
        const ull *arr = &colMin[(size_t)col * N];
        int head = 0, tail = 0;
        for (int i = 0; i < N; ++i) {
            while (head < tail && arr[dqi[tail - 1]] >= arr[i]) --tail;
            dqi[tail++] = i;
            if (dqi[head] <= i - K) ++head;
            if (i >= K - 1) {
                sum += (long long)(arr[dqi[head]] % MOD);
                if (sum >= MOD) sum -= MOD;
            }
        }
    }
    printf("%lld\n", sum % MOD);
    return 0;
}
