#include <cstdio>
#include <vector>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<long long> h(N);
for(int i=0;i<N;i++)scanf("%lld",&h[i]);
std::vector<int> inc(N,1),dec(N,1);
for(int i=1;i<N;i++)if(h[i]>h[i-1])inc[i]=inc[i-1]+1;
for(int i=N-2;i>=0;i--)if(h[i]>h[i+1])dec[i]=dec[i+1]+1;
int ans=0;for(int i=0;i<N;i++){int s=inc[i]+dec[i]-1;if(s>ans)ans=s;}
printf("%d\n",ans);return 0;}