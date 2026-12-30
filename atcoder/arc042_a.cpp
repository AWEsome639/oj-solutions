#include <cstdio>
int main(){int n,m;scanf("%d %d",&n,&m);static int a[100005];static int seen[100005];for(int i=0;i<m;i++)scanf("%d",a+i);for(int i=m-1;i>=0;i--){if(!seen[a[i]]){seen[a[i]]=1;printf("%d\n",a[i]);}}for(int i=1;i<=n;i++)if(!seen[i])printf("%d\n",i);return 0;}
