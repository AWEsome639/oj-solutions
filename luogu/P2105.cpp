#include <cstdio>
#include <vector>
int main(){int n,m,K;if(scanf("%d %d %d",&n,&m,&K)!=3)return 0;
std::vector<char> row(n+2,0),col(m+2,0),d1(n+m+3,0),d2(n+m+3,0);
for(int i=0;i<K;i++){int x,y;scanf("%d %d",&x,&y);row[x]=1;col[y]=1;d1[x+y]=1;d2[x-y+m+1]=1;}
long long cnt=0;
for(int x=1;x<=n;x++)for(int y=1;y<=m;y++)if(!row[x]&&!col[y]&&!d1[x+y]&&!d2[x-y+m+1])cnt++;
printf("%lld\n",cnt);return 0;}
