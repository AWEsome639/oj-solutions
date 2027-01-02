#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) scanf("%lld", &a[i]);
    sort(a.begin(), a.end(), greater<long long>());
    unordered_map<long long, int> cnt;
    cnt.reserve((size_t)N * 2 + 10);
    for (int i = 0; i < N; i++) cnt[a[i]]++;
    long long pairs = 0;
    for (int i = 0; i < N; i++) {
        long long x = a[i];
        if (cnt[x] <= 0) continue;
        long long p = 1;
        while (p <= x) p <<= 1;
        bool done = false;
        for (; p <= 3000000000LL; p <<= 1) {
            long long need = p - x;
            if (need <= 0) continue;
            if (need == x) {
                if (cnt[x] >= 2) { cnt[x] -= 2; pairs++; done = true; break; }
            } else {
                auto it = cnt.find(need);
                if (it != cnt.end() && it->second > 0 && it->first != x) {
                    it->second--; cnt[x]--; pairs++; done = true; break;
                }
            }
        }
        if (!done) cnt[x]--;
    }
    printf("%lld\n", pairs);
    return 0;
}
