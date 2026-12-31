#include <cstdio>
#include <vector>
int main(){
    long long N, Q;
    if (scanf("%lld %lld", &N, &Q) != 2) return 0;
    std::vector<long long> pre((size_t)N + 1, 0);
    for (long long i = 1; i <= N; i++){ long long a; scanf("%lld", &a); pre[(size_t)i] = pre[(size_t)i-1] + a; }
    for (long long q = 0; q < Q; q++){
        long long l, r; scanf("%lld %lld", &l, &r);
        printf("%lld\n", pre[(size_t)r] - pre[(size_t)l-1]);
    }
    return 0;
}
