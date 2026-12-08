#include <cstdio>
int main(){
    unsigned long long n;
    if(scanf("%llu",&n)!=1)return 0;
    // 32 位：高 16 位与低 16 位交换
    unsigned long long hi=(n>>16)&0xFFFFULL;
    unsigned long long lo=n&0xFFFFULL;
    unsigned long long ans=(lo<<16)|hi;
    printf("%llu\n", ans);
    return 0;
}
