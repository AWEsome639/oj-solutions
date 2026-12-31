#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    long long N;
    if (scanf("%lld", &N) != 1) return 0;
    std::vector<long long> a((size_t)N);
    for (long long i = 0; i < N; i++) scanf("%lld", &a[(size_t)i]);
    std::sort(a.begin(), a.end());
    long long ans = 0;
    long long n = N;
    while (n > 3){
        long long a1 = a[0], a2 = a[1];
        long long an = a[(size_t)(n-1)], an1 = a[(size_t)(n-2)];
        long long opt1 = 2*a2 + a1 + an;      // fastest pair shuttles
        long long opt2 = 2*a1 + an1 + an;     // fastest escorts each slow one
        ans += std::min(opt1, opt2);
        n -= 2;
    }
    if (n == 3) ans += a[0] + a[1] + a[2];
    else if (n == 2) ans += a[1];
    else if (n == 1) ans += a[0];
    printf("%lld\n", ans);
    return 0;
}
