#include <bits/stdc++.h>
using namespace std;
int p[10005],v[10005],e[10005];
int f(int x){return p[x]==x?x:p[x]=f(p[x]);}
int main(){int t;scanf("%d",&t);while(t--){int m,n;scanf("%d %d",&m,&n);for(int i=0;i<n;i++){p[i]=i;v[i]=1;e[i]=0;}while(m--){int a,b;scanf("%d %d",&a,&b);int ra=f(a),rb=f(b);if(ra==rb)e[ra]++;else{if(v[ra]<v[rb])swap(ra,rb);p[rb]=ra;v[ra]+=v[rb];e[ra]+=e[rb]+1;}}bool ok=1;for(int i=0;i<n;i++)if(p[i]==i&&e[i]>v[i])ok=0;puts(ok?"successful hashing":"rehash necessary");}return 0;}
