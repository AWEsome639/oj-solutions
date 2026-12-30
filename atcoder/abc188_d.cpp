#include <cstdio>
#include <map>
#include <algorithm>
using namespace std;
int main(){int n;long long C;scanf("%d %lld",&n,&C);map<long long,long long> m;
 for(int i=0;i<n;i++){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);m[a]+=c;m[b+1]-=c;}
 long long cur=0,ans=0;bool first=true;long long prev=0;
 for(map<long long,long long>::iterator it=m.begin();it!=m.end();++it){
   long long x=it->first;if(!first&&x>prev){ans+=(x-prev)*min(cur,C);}
   if(first){first=false;}
   prev=x;cur+=it->second;}
 printf("%lld\n",ans);return 0;}
