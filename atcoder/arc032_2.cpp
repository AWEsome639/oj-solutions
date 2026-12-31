#include <cstdio>
int p[100005];
int f(int x){return p[x]==x?x:p[x]=f(p[x]);}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;for(int i=1;i<=N;i++)p[i]=i;
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);int x=f(a),y=f(b);if(x!=y)p[y]=x;}
int c=0;for(int i=1;i<=N;i++)if(f(i)==i)c++;
printf("%d\n",c-1);return 0;}