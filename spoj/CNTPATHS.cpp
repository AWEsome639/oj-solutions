#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
const long long MOD=1000000007LL;
static int SZ;
static vector<vector<long long> > mul(const vector<vector<long long> >&a, const vector<vector<long long> >&b){
  int n=SZ;
  vector<vector<long long> > c(n, vector<long long>(n,0));
  for(int i=0;i<n;i++) for(int k=0;k<n;k++){ long long aik=a[i][k]; if(!aik) continue;
    const vector<long long> &bk=b[k];
    for(int j=0;j<n;j++){ long long bkj=bk[j]; if(!bkj) continue; c[i][j]=(c[i][j]+aik*bkj)%MOD; } }
  return c;
}
int main(){
  int TOTAL; if(scanf("%d",&TOTAL)!=1) return 0;
  for(int tc=1;tc<=TOTAL;tc++){
    int N; long long T; scanf("%d %lld",&N,&T);
    char g[10][10]; memset(g,0,sizeof g);
    for(int i=0;i<N;i++) scanf("%s", g[i]);
    static int padj[128][128]; memset(padj,0,sizeof padj);
    int V=N;
    for(int i=0;i<N;i++) for(int j=0;j<N;j++){
      char c=g[i][j]; if(c<'1'||c>'9') continue;
      int w=c-'0';
      int cur=i;
      for(int t=1;t<w;t++){ int nn=V++; padj[cur][nn]=1; cur=nn; }
      padj[cur][j]=1;
    }
    int M=V; SZ=2*M;
    vector<vector<long long> > B(SZ, vector<long long>(SZ,0));
    for(int i=0;i<M;i++) for(int j=0;j<M;j++) if(padj[i][j]){ B[i][j]=1; B[i][M+j]=1; }
    for(int i=0;i<M;i++) B[M+i][M+i]=1;
    vector<vector<long long> > R(SZ, vector<long long>(SZ,0));
    for(int i=0;i<SZ;i++) R[i][i]=1;
    long long e=T;
    while(e>0){ if(e&1) R=mul(R,B); B=mul(B,B); e>>=1; }
    printf("Case #%d: %lld\n", tc, R[0][M+1]%MOD);
  }
  return 0;
}
