// P1244 [NOI2000] 青蛙过河
// 经典结论：n 个石墩、m 片荷叶时，最多能过河 (m+1) * 2^n 只青蛙。
// 直观：每多一个石墩，可承载的青蛙数翻倍（石墩能当"中转站"叠一摞），m 片荷叶各多容纳一只。
#include <cstdio>
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    long long ans=(long long)(m+1) << n;   // (m+1)*2^n
    printf("%lld\n", ans);
    return 0;
}
