#include <cstdio>
#include <unordered_map>
int main() {
    long long H, W;
    int N;
    if (scanf("%lld %lld %d", &H, &W, &N) != 3) return 0;
    std::unordered_map<long long, int> mp;
    mp.reserve(1 << 12);
    for (int i = 0; i < N; i++) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        for (int dr = -2; dr <= 0; dr++) {
            long long r = a + dr;
            if (r < 1 || r + 2 > H) continue;
            for (int dc = -2; dc <= 0; dc++) {
                long long c = b + dc;
                if (c < 1 || c + 2 > W) continue;
                long long key = (r << 32) ^ (c & 0xffffffffLL);
                mp[key]++;
            }
        }
    }
    long long ans[10];
    for (int j = 0; j < 10; j++) ans[j] = 0;
    for (std::unordered_map<long long, int>::iterator it = mp.begin(); it != mp.end(); ++it) {
        int c = it->second;
        if (c > 9) c = 9;
        ans[c]++;
    }
    ans[0] += (H - 2) * (W - 2) - (long long)mp.size();
    for (int j = 0; j < 10; j++) printf("%lld\n", ans[j]);
    return 0;
}
