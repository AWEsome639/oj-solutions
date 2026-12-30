#include <cstdio>
#include <map>
int main(){
  int n; scanf("%d",&n);
  std::map<long long,int> f;
  for(int i=0;i<n;i++){ long long x; scanf("%lld",&x); f[x]++; }
  long long ans=0;
  for(std::map<long long,int>::iterator it=f.begin();it!=f.end();++it){
    long long v=it->first, c=it->second;
    if(c>=v) ans += c-v; else ans += c;
  }
  printf("%lld\n",ans);
}
