// P11384 [POI 2024/2025 R1] Usuwanie
// 每次只能移除两个"和是偶数"的数，即两个同奇偶的数。设 [a,b] 中奇数 O 个、偶数 E 个，
// 则最多移除 2*(floor(O/2)+floor(E/2)) = (O - O%2) + (E - E%2) 个，剩下的最多各一个。
#include <cstdio>
int main(){
    long long a,b;
    if(scanf("%lld %lld",&a,&b)!=2) return 0;
    long long odds = (b+1)/2 - a/2;      // [a,b] 中的奇数个数
    long long evens = (b-a+1) - odds;    // 偶数个数
    printf("%lld\n", (odds - (odds&1)) + (evens - (evens&1)));
    return 0;
}
