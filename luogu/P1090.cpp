#include <cstdio>
#include <queue>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::priority_queue<long long,std::vector<long long>,std::greater<long long>> pq;
for(int i=0;i<n;i++){long long x;scanf("%lld",&x);pq.push(x);}
long long total=0;while(pq.size()>1){long long a=pq.top();pq.pop();long long b=pq.top();pq.pop();long long s=a+b;total+=s;pq.push(s);}
printf("%lld\n",total);return 0;}
