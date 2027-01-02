#include <cstdio>
#include <queue>
#include <vector>
int main(){int q;scanf("%d",&q);std::priority_queue<long long,std::vector<long long>,std::greater<long long> > pq;for(int i=0;i<q;i++){int t;scanf("%d",&t);if(t==1){long long x;scanf("%lld",&x);pq.push(x);}else if(t==2){printf("%lld\n",pq.top());}else{pq.pop();}}return 0;}
