#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
  int N; long long D;
  if(scanf("%d %lld",&N,&D)!=2) return 0;
  vector<long long> a(N);
  for(int i=0;i<N;i++) scanf("%lld",&a[i]);
  sort(a.begin(),a.end());
  const long long MOD=1000000009LL;
  long long ans=1;
  for(int i=0;i<N;i++){
    long long lim=a[i]-D;
    int lo=(int)(lower_bound(a.begin(),a.begin()+i,lim)-a.begin());
    long long cnt=i-lo;
    ans=ans%MOD*((cnt+1)%MOD)%MOD;
  }
  printf("%lld\n",ans%MOD);
  return 0;
}
