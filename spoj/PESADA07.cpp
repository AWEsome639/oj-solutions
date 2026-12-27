#include <stdio.h>
int p[105];
int find(int x){if(p[x]==x)return x;return p[x]=find(p[x]);}
int main(){int t,n,i,j,v,c,a,b;scanf("%d",&t);while(t--){scanf("%d",&n);for(i=0;i<n;i++)p[i]=i;c=n;for(i=0;i<n;i++){for(j=0;j<n;j++){scanf("%d",&v);if(v&&i<j){a=find(i);b=find(j);if(a!=b){p[a]=b;c--;}}}}printf("%d\n",c);}return 0;}
