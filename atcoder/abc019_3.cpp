#include <cstdio>
#include <set>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::set<long long> st;
for(int i=0;i<N;i++){long long x;scanf("%lld",&x);while(x%2==0)x/=2;st.insert(x);}
printf("%d\n",(int)st.size());return 0;}