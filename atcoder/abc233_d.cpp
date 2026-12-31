#include <cstdio>
#include <map>
using namespace std;
int main(){
  int N; long long K;
  if(scanf("%d %lld",&N,&K)!=2) return 0;
  map<long long,long long> cnt;
  cnt[0]=1;
  long long s=0, ans=0;
  for(int i=0;i<N;i++){
    long long a; scanf("%lld",&a);
    s+=a;
    map<long long,long long>::iterator it=cnt.find(s-K);
    if(it!=cnt.end()) ans+=it->second;
    cnt[s]++;
  }
  printf("%lld\n", ans);
  return 0;
}
