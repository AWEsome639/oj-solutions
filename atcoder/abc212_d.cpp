#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
int main(){int q;if(scanf("%d",&q)!=1)return 0;
priority_queue<long long,vector<long long>,greater<long long> > pq;long long add=0;
for(int i=0;i<q;i++){int t;scanf("%d",&t);if(t==1){long long x;scanf("%lld",&x);pq.push(x-add);}
 else if(t==2){long long x;scanf("%lld",&x);add+=x;}
 else {printf("%lld\n",pq.top()+add);pq.pop();}}
return 0;}
