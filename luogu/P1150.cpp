// P1150 Peter 的烟：n 根烟，每 k（k>1）个烟蒂换 1 根新烟，问最终能吸多少根。
// 直接模拟兑换：每轮 newC = butts/k 根，烟蒂变成 butts%k + newC，直到不足 k 个。
// 输入可能有多组（每组一行），按行处理到 EOF。
#include <cstdio>
int main(){
    long long n,k;
    while(scanf("%lld %lld",&n,&k)==2){
        long long total=n, butts=n;
        while(butts>=k){
            long long nc=butts/k;
            total+=nc;
            butts=butts%k+nc;
        }
        printf("%lld\n", total);
    }
    return 0;
}
