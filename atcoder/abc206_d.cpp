#include <cstdio>
int par[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int n;scanf("%d",&n);static int a[200005];for(int i=0;i<n;i++)scanf("%d",a+i);for(int i=1;i<=200000;i++)par[i]=i;for(int i=0;i<n/2;i++){int x=find(a[i]),y=find(a[n-1-i]);if(x!=y)par[x]=y;}static int used[200005],seen[200005];for(int i=0;i<n;i++)used[a[i]]=1;for(int v=1;v<=200000;v++)if(used[v])seen[find(v)]++;long long ans=0;for(int v=1;v<=200000;v++)if(seen[v]>0)ans+=seen[v]-1;printf("%lld\n",ans);return 0;}
