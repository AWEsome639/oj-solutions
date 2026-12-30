#include <cstdio>
#include <map>
#include <vector>
#include <algorithm>
int main(){
  int n; scanf("%d",&n);
  std::map<long long,int> f;
  for(int i=0;i<n;i++){ long long x; scanf("%lld",&x); f[x]++; }
  std::vector<long long> s;
  for(std::map<long long,int>::iterator it=f.begin();it!=f.end();++it)
    for(int k=0;k<it->second/2;k++) s.push_back(it->first);
  std::sort(s.rbegin(),s.rend());
  if(s.size()<2) printf("0\n"); else printf("%lld\n", s[0]*s[1]);
}
