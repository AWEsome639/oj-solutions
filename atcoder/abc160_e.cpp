#include <cstdio>
#include <vector>
#include <algorithm>
int main(){ int X,Y,A,B,C; if(scanf("%d %d %d %d %d",&X,&Y,&A,&B,&C)!=5) return 0;
 std::vector<long long> p(A),q(B),r(C);
 for(int i=0;i<A;i++) scanf("%lld",&p[i]);
 for(int i=0;i<B;i++) scanf("%lld",&q[i]);
 for(int i=0;i<C;i++) scanf("%lld",&r[i]);
 std::sort(p.rbegin(),p.rend()); std::sort(q.rbegin(),q.rend());
 std::vector<long long> all; for(int i=0;i<X;i++) all.push_back(p[i]); for(int i=0;i<Y;i++) all.push_back(q[i]);
 for(int i=0;i<C;i++) all.push_back(r[i]);
 std::sort(all.rbegin(),all.rend());
 long long sum=0; for(int i=0;i<X+Y;i++) sum+=all[i];
 printf("%lld\n",sum); return 0;}
