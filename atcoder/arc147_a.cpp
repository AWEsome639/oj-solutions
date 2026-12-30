#include <cstdio>
#include <set>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
 std::multiset<long long> s;for(int i=0;i<n;i++){long long a;scanf("%lld",&a);s.insert(a);}
 long long cnt=0;
 while(s.size()>1){
  std::multiset<long long>::iterator itMax=std::prev(s.end()),itMin=s.begin();
  long long mx=*itMax,mn=*itMin;
  if(mx==mn)break;
  long long r=mx%mn;
  s.erase(itMax);
  if(r>0)s.insert(r);
  cnt++;
 }
 printf("%lld\n",cnt);return 0;}
