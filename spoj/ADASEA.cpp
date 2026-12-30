#include <cstdio>
using namespace std;
static long long gcdll(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a<0?-a:a; }
static char grid[1005][1005];
static int par[1000005];
static int szz[1000005];
static int findp(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int N,M; scanf("%d %d",&N,&M);
    for(int i=0;i<N;i++) scanf("%s", grid[i]);
    int tot=N*M;
    for(int i=0;i<tot;i++){ par[i]=i; szz[i]=1; }
    for(int i=0;i<N;i++) for(int j=0;j<M;j++){
      if(grid[i][j]!='#') continue;
      int id=i*M+j;
      if(j+1<M && grid[i][j+1]=='#'){ int a=findp(id), b=findp(id+1); if(a!=b){ par[b]=a; szz[a]+=szz[b]; } }
      if(i+1<N && grid[i+1][j]=='#'){ int a=findp(id), b=findp(id+M); if(a!=b){ par[b]=a; szz[a]+=szz[b]; } }
    }
    long long num=0;
    for(int i=0;i<N;i++) for(int j=0;j<M;j++){
      if(grid[i][j]!='#') continue;
      int id=i*M+j;
      if(findp(id)==id){ long long s=szz[id]; num += s*s; }
    }
    if(num==0){ printf("0\n"); continue; }
    long long den=(long long)N*M;
    long long g=gcdll(num,den);
    num/=g; den/=g;
    if(den==1) printf("%lld\n", num);
    else printf("%lld / %lld\n", num, den);
  }
  return 0;
}
