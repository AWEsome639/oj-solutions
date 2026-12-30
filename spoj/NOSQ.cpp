#include <cstdio>
static char sq[100005];
static int pre[10][100005];
int main(){
    const int M=100000;
    for(int i=1;i<=M;i++) sq[i]=1;
    for(int p=2;p*p<=M;p++){
        if(!sq[p]) continue;
        int s=p*p;
        for(int k=s;k<=M;k+=s) sq[k]=0;
    }
    for(int d=0;d<10;d++){
        int *pr=pre[d];
        pr[0]=0;
        for(int n=1;n<=M;n++){
            int x=n, has=0;
            while(x>0){ if(x%10==d){has=1;break;} x/=10; }
            pr[n]=pr[n-1]+((sq[n]&&has)?1:0);
        }
    }
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int a,b,d; scanf("%d %d %d",&a,&b,&d);
        printf("%d\n", pre[d][b]-pre[d][a-1]);
    }
    return 0;
}
