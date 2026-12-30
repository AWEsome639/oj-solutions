#include <cstdio>
#include <vector>
using namespace std;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;vector<int> c(m+1,0);for(int i=0;i<n;i++){int x;scanf("%d",&x);c[x]++;}int best=-1;for(int v=0;v<=m;v++)if(c[v]*2>n){best=v;break;}if(best<0)printf("?\n");else printf("%d\n",best);return 0;}
