#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    long long K;
    if (scanf("%d %lld", &N, &K) != 2) return 1;
    vector<long long> b(N + 1, 0);
    long long p = 0;
    for (int i = 1; i <= N; i++) {
        long long a;
        scanf("%lld", &a);
        a %= K;
        p = (p + a) % K;
        long long v = (p - (long long)i) % K;
        if (v < 0) v += K;
        b[i] = v;
    }
    long long ans = 0;
    unordered_map<long long, long long> cnt;
    cnt.reserve((size_t)(N + 5) * 4);
    cnt.max_load_factor(0.7f);
    for (int r = 0; r <= N; r++) {
        long long idx = (long long)r - K;
        if (idx >= 0) cnt[b[idx]]--;
        long long key = b[r];
        auto it = cnt.find(key);
        if (it != cnt.end()) ans += it->second;
        cnt[key]++;
    }
    printf("%lld\n", ans);
    return 0;
}
