#include <cstdio>
typedef long long ll;
ll L,R;
int ans=0;
int digitSum(ll x){ int s=0; while(x){ s+=x%10; x/=10; } return s; }
void dfs(ll x){
    if(x>R) return;
    if(x>=L && x>0){
        ll sq=x*x;
        int sx=digitSum(x);
        if(digitSum(sq)==sx*sx) ans++;
    }
    for(int d=0;d<=3;d++){
        ll nx=x*10+d;
        if(nx==0) continue;
        if(nx>R) break;
        dfs(nx);
    }
}
int main(){
    if(scanf("%lld %lld",&L,&R)!=2)return 0;
    for(int d=1;d<=3;d++) if(d<=R) dfs(d);
    printf("%d\n", ans);
    return 0;
}
