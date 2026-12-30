#include <cstdio>
#include <queue>
#include <vector>
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;
std::priority_queue<int,std::vector<int>,std::greater<int>> pq;
for(int i=1;i<=n;i++){int x;scanf("%d",&x);pq.push(x);if((int)pq.size()>k)pq.pop();
 if(i>=k)printf("%d\n",pq.top());}
return 0;}
