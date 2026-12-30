#include <cstdio>
#include <vector>
#include <algorithm>
int main(){long long H,W;int N,Q;if(scanf("%lld %lld %d %d",&H,&W,&N,&Q)!=4)return 0;
std::vector<long long> rs,cs;
for(int i=0;i<N;i++){long long r,c;scanf("%lld %lld",&r,&c);rs.push_back(r);cs.push_back(c);}
std::sort(rs.begin(),rs.end());std::sort(cs.begin(),cs.end());
for(int q=0;q<Q;q++){int t;long long a,b;scanf("%d %lld %lld",&t,&a,&b);
 if(t==1){long long hi=std::upper_bound(rs.begin(),rs.end(),b)-rs.begin(); long long lo=std::lower_bound(rs.begin(),rs.end(),a)-rs.begin(); printf("%lld\n",hi-lo);}
 else {long long hi=std::upper_bound(cs.begin(),cs.end(),b)-cs.begin(); long long lo=std::lower_bound(cs.begin(),cs.end(),a)-cs.begin(); printf("%lld\n",hi-lo);} }
return 0;}
