#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;
vector<pair<long long,int> > ev;
for(int i=0;i<n;i++){long long a,b;scanf("%lld %lld",&a,&b);ev.push_back(make_pair(a,1));ev.push_back(make_pair(a+b,-1));}
sort(ev.begin(),ev.end());
vector<long long> ans(n+2,0);
long long cur=0;long long prev=ev[0].first;
size_t i=0;
while(i<ev.size()){
 long long d=ev[i].first;
 ans[cur]+=d-prev;
 while(i<ev.size()&&ev[i].first==d){cur+=ev[i].second;i++;}
 prev=d;}
for(int k=1;k<=n;k++){if(k>1)printf(" ");printf("%lld",ans[k]);}
printf("\n");
return 0;}
