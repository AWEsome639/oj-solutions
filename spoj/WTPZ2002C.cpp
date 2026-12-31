#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
static char *_b;static size_t _l,_p;
static void init(){size_t cap=1<<20,sz=0;_b=(char*)malloc(cap);
 while(1){if(sz+4096>cap){cap*=2;_b=(char*)realloc(_b,cap);}
  size_t r=fread(_b+sz,1,4096,stdin);if(!r)break;sz+=r;}_l=sz;_p=0;}
static bool tok(long long &v){while(_p<_l&&(_b[_p]<'0'||_b[_p]>'9')&&_b[_p]!='-')_p++;
 if(_p>=_l)return false;int sg=1;if(_b[_p]=='-'){sg=-1;_p++;}
 long long x=0;while(_p<_l&&_b[_p]>='0'&&_b[_p]<='9'){x=x*10+(_b[_p]-'0');_p++;}v=sg*x;return true;}
int main(){
 init();
 long long d; if(!tok(d))return 0;
 const long long INF=(long long)4e18;
 std::vector<long long> dp,ndp,has,L,R;
 for(long long t=0;t<d;t++){
  long long N,M; if(!tok(N))break; if(!tok(M))break;
  dp.assign(N+2,INF); dp[1]=0;
  has.assign(N+2,0); L.assign(N+2,0); R.assign(N+2,0);
  for(long long i=0;i<M;i++){
   long long n; tok(n);
   for(long long j=0;j<n;j++){long long x;tok(x);has[x]=1;}
   long long last=0;
   for(long long p2=1;p2<=N;p2++){ if(has[p2])last=p2; L[p2]=last; }
   long long nx=N+1;
   for(long long p2=N;p2>=1;p2--){ if(has[p2])nx=p2; R[p2]=nx; }
   ndp.assign(N+2,INF);
   for(long long p2=1;p2<=N;p2++){
    if(dp[p2]>=INF)continue;
    if(has[p2]){ if(dp[p2]<ndp[p2])ndp[p2]=dp[p2]; continue; }
    long long a=L[p2],b2=R[p2];
    if(a>0){ long long c=dp[p2]+(p2-a); if(c<ndp[a])ndp[a]=c; }
    if(b2<=N){ long long c=dp[p2]+(b2-p2); if(c<ndp[b2])ndp[b2]=c; }
   }
   dp.swap(ndp);
   for(long long p2=1;p2<=N;p2++)has[p2]=0;
  }
  long long best=INF;
  for(long long p2=1;p2<=N;p2++)if(dp[p2]<best)best=dp[p2];
  printf("%lld\n",best);
 }
 return 0;
}
