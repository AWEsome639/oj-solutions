#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int n; long long fish[100005], pre[100005];
struct Ship{int b,d;};
bool cmpS(const Ship&x,const Ship&y){return x.b<y.b;}
int main(){
  if(scanf("%d",&n)!=1) return 0;
  for(int i=1;i<=n;i++){ long long v; scanf("%lld",&v); fish[i]=fish[i-1]+v; }
  int m; scanf("%d",&m);
  vector<Ship> s(m);
  for(int i=0;i<m;i++) scanf("%d %d",&s[i].b,&s[i].d);
  sort(s.begin(), s.end(), cmpS);
  // dp over right endpoints
  vector<long long> cur(n+2,-1), prev(n+2,-1);
  int lo=0, hi=0; // support of prev
  for(int k=0;k<m;k++){
    int b=s[k].b, d=s[k].d;
    int xlo=max(b, d), xhi=min(n, b+d-1);
    // running max over prev support positions <= q
    long long run=-1; int ptr=lo;
    for(int x=xlo;x<=xhi;x++){
      int q=x-d;
      if(k>0){
        while(ptr<=hi && ptr<=q){ if(prev[ptr]>run) run=prev[ptr]; ptr++; }
        if(run<0){ cur[x]=-1; continue; }
      }
      long long sm=fish[x]-fish[x-d];
      cur[x]=(k>0? run+sm: sm);
    }
    // clear prev, copy
    for(int p=lo;p<=hi;p++) prev[p]=-1;
    for(int x=xlo;x<=xhi;x++) prev[x]=cur[x];
    for(int p=xlo;p<=xhi;p++) cur[p]=-1;
    lo=xlo; hi=xhi;
  }
  long long ans=0;
  for(int p=lo;p<=hi;p++) if(prev[p]>ans) ans=prev[p];
  printf("%lld\n",ans);
  return 0;
}
