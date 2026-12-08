#include <cstdio>
#include <set>
#include <algorithm>
static char g[5][5];static std::set<int> seen;static int cnt7=0;
static void dfs(int mask,int size,int jc,int hc){
 if(size==7){if(jc>hc)cnt7++;return;}
 // expand: for each cell in mask, its neighbors
 for(int i=0;i<25;i++)if(mask>>i&1){int r=i/5,c=i%5;
  int dr[4]={1,-1,0,0},dc[4]={0,0,1,-1};
  for(int k=0;k<4;k++){int nr=r+dr[k],nc=c+dc[k];if(nr<0||nr>4||nc<0||nc>4)continue;int ni=nr*5+nc;if(mask>>ni&1)continue;
   int nm=mask|(1<<ni);if(seen.count(nm))continue;seen.insert(nm);
   if(g[nr][nc]=='J')dfs(nm,size+1,jc+1,hc);else dfs(nm,size+1,jc,hc);}}}
int main(){for(int i=0;i<5;i++){static char line[8];if(scanf("%s",line)!=1)return 0;for(int j=0;j<5;j++)g[i][j]=line[j];}
for(int s=0;s<25;s++){int jc=(g[s/5][s%5]=='J')?1:0,hc=1-jc;
 int mask=1<<s;dfs(mask,1,jc,hc);}
printf("%d\n",cnt7);return 0;}
