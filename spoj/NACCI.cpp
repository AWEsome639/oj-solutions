#include <cstdio>
#include <cstring>
typedef unsigned long long ull;
int N;
ull MOD;
struct Mat{ ull a[30][30]; };
Mat mul(Mat &x, Mat &y){
    Mat r; memset(&r,0,sizeof(r));
    for(int i=0;i<N;i++){
        for(int k=0;k<N;k++){
            if(!x.a[i][k]) continue;
            ull xv=x.a[i][k];
            for(int j=0;j<N;j++){
                if(!y.a[k][j]) continue;
                r.a[i][j]=(r.a[i][j]+xv*y.a[k][j])%MOD;
            }
        }
    }
    return r;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,K; long long L;
        scanf("%d %d %lld",&n,&K,&L);
        MOD=1; for(int i=0;i<K;i++) MOD*=10;
        N=n;
        if(L < (long long)n){ printf("%lld\n", L % (long long)MOD); continue; }
        Mat base; memset(&base,0,sizeof(base));
        for(int j=0;j<n;j++) base.a[0][j]=1;
        for(int i=1;i<n;i++) base.a[i][i-1]=1;
        Mat res; memset(&res,0,sizeof(res));
        for(int i=0;i<n;i++) res.a[i][i]=1;
        long long e=L-(long long)(n-1);
        Mat cur=base;
        while(e>0){
            if(e&1) res=mul(res,cur);
            cur=mul(cur,cur);
            e>>=1;
        }
        ull ans=0;
        for(int j=0;j<n;j++) ans=(ans + res.a[0][j]*(ull)(n-1-j))%MOD;
        printf("%llu\n",ans);
    }
    return 0;
}
