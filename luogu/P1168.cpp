#include <cstdio>
#include <queue>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::priority_queue<long long> lo; // max-heap (smaller half)
std::priority_queue<long long,std::vector<long long>,std::greater<long long>> hi; // min-heap (larger half)
for(int i=1;i<=n;i++){long long x;scanf("%lld",&x);
 if(lo.empty()||x<=lo.top())lo.push(x);else hi.push(x);
 if((int)lo.size()<(int)hi.size()+1){lo.push(hi.top());hi.pop();}
 else if((int)lo.size()>(int)hi.size()+1){hi.push(lo.top());lo.pop();}
 if(i%2==1)printf("%lld\n",lo.top());}
return 0;}
