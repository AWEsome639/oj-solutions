#include <cstdio>
static int p2[100005], p3[100005], p5[100005];
int main(){
    int N,Q;
    if(scanf("%d %d",&N,&Q)!=2) return 0;
    long long e2=0,e3=0,e5=0;
    for(int i=1;i<=N;i++){
        long long x; scanf("%lld",&x);
        while(x%2==0){ e2++; x/=2; }
        while(x%3==0){ e3++; x/=3; }
        while(x%5==0){ e5++; x/=5; }
        p2[i]=e2; p3[i]=e3; p5[i]=e5;
    }
    while(Q--){
        int L,R,S; scanf("%d %d %d",&L,&R,&S);
        long long a2=p2[R]-p2[L-1], a3=p3[R]-p3[L-1], a5=p5[R]-p5[L-1];
        long long ans;
        if(S==2) ans=a2;
        else if(S==3) ans=a3;
        else if(S==4) ans=a2/2;
        else if(S==5) ans=a5;
        else { ans=a2; if(a3<ans) ans=a3; }
        printf("%lld\n", ans);
    }
    return 0;
}
