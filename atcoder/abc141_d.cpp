#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
priority_queue<long long> pq;
for(int i=0;i<n;i++){long long a;scanf("%lld",&a);pq.push(a);}
for(int i=0;i<m;i++){if(pq.empty())break;long long t=pq.top();pq.pop();t/=2;pq.push(t);}
long long ans=0;
while(!pq.empty()){ans+=pq.top();pq.pop();}
printf("%lld\n",ans);
return 0;}
