// P1672 [USACO05FEB] Feed Accounting S
// 差分统计第 1..D 天每天的吃料量（每头牛 [来,走] 区间各吃 1 千克/天，边界含）。
// 需要消耗 F1-F2 千克；从第 D 天往回累加，第一次累加和达到该值的那天即为答案（多解取最近=最大）。
#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int C; long long F1,F2; int D;
    if(scanf("%d %lld %lld %d",&C,&F1,&F2,&D)!=4) return 0;
    static long long diff[2005];
    for(int i=0;i<C;i++){
        int a,b; scanf("%d %d",&a,&b);
        if(a>D) continue;
        if(b>D) b=D;
        if(a<1) a=1;
        diff[a]+=1; diff[b+1]-=1;
    }
    static long long day[2005];
    long long cur=0;
    for(int t=1;t<=D;t++){ cur+=diff[t]; day[t]=cur; }
    long long need=F1-F2;
    long long acc=0; int ans=D;
    for(int t=D;t>=1;t--){
        acc+=day[t];
        if(acc>=need){ ans = (acc==need)? t : t+1; break; }
    }
    if(need<=0) ans=D+1;      // 极端：不需要消耗，最近一次即今天之后（理论上不会出现）
    printf("%d\n", ans);
    return 0;
}
