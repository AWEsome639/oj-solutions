#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    long long K;
    if (scanf("%d %lld", &N, &K) != 2) return 0;
    vector<long long> P(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        long long a;
        scanf("%lld", &a);
        P[i + 1] = P[i] + (a - K);
    }
    vector<long long> all = P;
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int M = (int)all.size();
    vector<int> bit(M + 2, 0);
    auto add = [&](int idx) { for (++idx; idx <= M; idx += idx & -idx) bit[idx]++; };
    auto sum = [&](int idx) { int s = 0; for (++idx; idx > 0; idx -= idx & -idx) s += bit[idx]; return s; };
    long long ans = 0;
    for (int i = 0; i <= N; ++i) {
        int pos = (int)(lower_bound(all.begin(), all.end(), P[i]) - all.begin());
        ans += sum(pos);
        add(pos);
    }
    printf("%lld\n", ans);
    return 0;
}
