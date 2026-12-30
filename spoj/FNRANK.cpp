#include <cstdio>
#include <algorithm>
static int mu[100005]; static int pr[100005], pc=0; static char comp[100005];
static long long floor_sum(long long n, long long m, long long a, long long b){
 long long ans=0;
 while(true){
  if(a>=m){ ans += (n-1)*n*(a/m)/2; a%=m; }
  if(b>=m){ ans += n*(b/m); b%=m; }
  long long ymax=a*n+b;
  if(ymax<m) break;
  n=ymax/m; b=ymax%m; std::swap(m,a);
 }
 return ans;
}
int main(){ for(int i=0;i<100005;i++) mu[i]=1;
 comp[0]=comp[1]=1; mu[1]=1;
 for(int i=2;i<100005;i++){ if(!comp[i]){ pr[pc++]=i; mu[i]=-1; }
  for(int j=0;j<pc&&(long long)i*pr[j]<100005;j++){ int v=i*pr[j]; comp[v]=1; if(i%pr[j]==0){ mu[v]=0; break; } else mu[v]=-mu[i]; } }
 int T; if(scanf("%d",&T)!=1) return 0;
 while(T--){ long long n,a,b; scanf("%lld %lld %lld",&n,&a,&b);
  long long rank=1;
  for(long long d=1; d<=n; d++){ if(mu[d]==0) continue;
   long long m=n/d;
   long long S=floor_sum(m+1, b, a, 0);
   rank += (long long)mu[d]*S; }
  printf("%lld\n", rank);
 }
 return 0;}
