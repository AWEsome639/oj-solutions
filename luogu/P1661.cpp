#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;static long long X[3005],Y[3005];for(int i=0;i<n;i++)scanf("%lld %lld",&X[i],&Y[i]);
std::vector<bool> in(n,false);std::vector<long long> best(n,1LL<<60);best[0]=0;long long maxEdge=0;
for(int it=0;it<n;it++){int u=-1;for(int i=0;i<n;i++)if(!in[i]&&(u<0||best[i]<best[u]))u=i;
 in[u]=true;if(best[u]>maxEdge)maxEdge=best[u];
 for(int v=0;v<n;v++)if(!in[v]){long long d=llabs(X[u]-X[v])+llabs(Y[u]-Y[v]);if(d<best[v])best[v]=d;}}
printf("%lld\n",(maxEdge+1)/2);return 0;}
