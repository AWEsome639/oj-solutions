#include <cstdio>
#include <vector>
using namespace std;
int p[100005];
int f(int x){while(p[x]!=x){p[x]=p[p[x]];x=p[x];}return x;}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;for(int i=1;i<=n;i++)p[i]=i;for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);int ra=f(a),rb=f(b);if(ra!=rb)p[ra]=rb;}int c=0;for(int i=1;i<=n;i++)if(f(i)==i)c++;printf("%d\n",c-1);return 0;}
