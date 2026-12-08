#include <cstdio>
using namespace std;
int cost[10]={6,2,5,5,4,5,6,3,7,6};   // 0..9 的火柴数
int matches(int x){
    if(x==0) return cost[0];
    int s=0;
    while(x>0){ s+=cost[x%10]; x/=10; }
    return s;
}
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    n-=4;                     // '+' 与 '=' 各两根
    int ans=0;
    // a+b=c，a,b 上限按 1000 枚举（1111 已需 8 根，n<=24 时不可能更大）
    for(int a=0;a<=1000;a++){
        int ca=matches(a);
        if(ca>=n) continue;
        for(int b=0;b<=1000;b++){
            int cb=matches(b);
            int cc=matches(a+b);
            if(ca+cb+cc==n) ans++;

        }
    }
    printf("%d\n",ans);
    return 0;
}
