#include <cstdio>
#include <vector>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;static std::vector<int> g[128];for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
static int col[128];for(int i=1;i<=N;i++){bool used[8]={false};for(int v:g[i])if(col[v])used[col[v]]=true;
 for(int c=1;c<=4;c++)if(!used[c]){col[i]=c;break;}}
for(int i=1;i<=N;i++)printf("%d",col[i]);printf("\n");return 0;}
