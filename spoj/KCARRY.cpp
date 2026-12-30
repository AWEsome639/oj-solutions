#include <cstdio>
#define MOD 1000000007

static int ans[1001][1001];
static int cur0[1002], cur1[1002], n0[1002], n1[1002];

int main(){
    for(int k=0;k<=1001;k++){cur0[k]=0;cur1[k]=0;}
    cur0[0]=1; ans[0][0]=1;
    for(int i=1;i<=1000;i++){
        for(int k=0;k<=i;k++){n0[k]=0;n1[k]=0;}
        for(int k=0;k<=i-1;k++){
            long long a=cur0[k], b=cur1[k];
            if(a==0&&b==0) continue;
            n1[k+1]=(int)((n1[k+1]+a*45)%MOD);
            n0[k]=(int)((n0[k]+a*55)%MOD);
            n1[k+1]=(int)((n1[k+1]+b*55)%MOD);
            n0[k]=(int)((n0[k]+b*45)%MOD);
        }
        for(int k=0;k<=i;k++){
            cur0[k]=n0[k]; cur1[k]=n1[k];
            ans[i][k]=(int)(((long long)n0[k]+n1[k])%MOD);
        }
    }
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,K;
        if(scanf("%d %d",&N,&K)!=2) break;
        if(N>1000) N=1000;
        if(K>N) printf("0\n");
        else printf("%d\n", ans[N][K]);
    }
    return 0;
}
