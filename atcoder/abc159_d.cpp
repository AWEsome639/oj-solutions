#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<int> a(n),c(200005,0);for(int i=0;i<n;i++){scanf("%d",&a[i]);c[a[i]]++;}
long long tot=0;for(int v=1;v<=n;v++) tot+=(long long)c[v]*(c[v]-1)/2;
for(int i=0;i<n;i++){long long r=tot-(c[a[i]]-1);printf("%lld\n",r);}
return 0;}
