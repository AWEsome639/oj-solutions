#include <cstdio>
using namespace std;
typedef long long ll;
const ll M=1000000007LL;
const int K=10;
struct Mat{ ll a[10][10]; };
Mat mul(const Mat&x, const Mat&y){
    Mat r; for(int i=0;i<K;i++)for(int j=0;j<K;j++){ ll s=0; for(int t=0;t<K;t++) s=(s+x.a[i][t]*y.a[t][j])%M; r.a[i][j]=s; }
    return r;
}
int isp(int x){
    if(x<2) return 0;
    for(int d=2;d*d<=x;d++) if(x%d==0) return 0;
    return 1;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll N; scanf("%lld",&N);
        Mat A; for(int i=0;i<K;i++)for(int j=0;j<K;j++) A.a[i][j]=0;
        for(int i=0;i<9;i++)for(int j=0;j<9;j++) A.a[i][j]= isp((i+1)+(j+1))?1:0;
        for(int i=0;i<9;i++){ ll s=0; for(int j=0;j<9;j++) s=(s+A.a[i][j])%M; A.a[i][9]=s; }
        A.a[9][9]=1;
        Mat P; for(int i=0;i<K;i++)for(int j=0;j<K;j++) P.a[i][j]=(i==j);
        Mat base=A; ll e=N-1;
        while(e>0){ if(e&1) P=mul(P,base); base=mul(base,base); e>>=1; }
        ll st[K]; for(int i=0;i<9;i++) st[i]=1; st[9]=9;
        ll out[K];
        for(int j=0;j<K;j++){ ll s=0; for(int t=0;t<K;t++) s=(s+st[t]*P.a[t][j])%M; out[j]=s; }
        ll ans=((out[9]-5)%M+M)%M;
        printf("%lld\n",ans);
    }
    return 0;
}
