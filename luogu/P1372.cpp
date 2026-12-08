#include <cstdio>
int main(){
    long long n,k;
    if(scanf("%lld %lld",&n,&k)!=2)return 0;
    // 从 1..n 中选 k 个数使 gcd 最大 ⇒ 答案 = floor(n/k)
    // （取 k, 2k, 3k, ..., k*k 需 k^2 <= n 时 gcd=k；否则更小的倍数）
    printf("%lld\n", n/k);
    return 0;
}
