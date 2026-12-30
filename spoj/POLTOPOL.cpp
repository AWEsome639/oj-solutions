#include <cstdio>
typedef __int128 i128;
static long long C[21][21];
static i128 b[22];
int main(){
    for(int n=0;n<=20;n++){ C[n][0]=1; for(int k=1;k<=n;k++) C[n][k]=C[n-1][k-1]+C[n-1][k]; }
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int d; scanf("%d",&d);
        long long c[20];
        for(int i=0;i<=d;i++) scanf("%lld",&c[i]);
        for(int i=0;i<=d+1;i++) b[i]=0;
        b[d+1]=(i128)c[d]/(d+1);
        for(int m=d-1;m>=0;m--){
            i128 s=0;
            for(int j=m+2;j<=d+1;j++){
                i128 t=(i128)C[j][m];
                if((j-m)&1) s+=t*b[j]; else s-=t*b[j];
            }
            b[m+1]=((i128)c[m]-s)/(m+1);
        }
        for(int i=0;i<=d;i++){
            long long v=(long long)b[i+1];
            printf("%lld%c", v, i<d?' ':'\n');
        }
    }
    return 0;
}
