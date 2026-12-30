#include <cstdio>
#include <vector>
using namespace std;
char g[305][305];int ans[305][305];int last[305];bool started=false;
int main(){int H,W,K;scanf("%d %d %d",&H,&W,&K);
 for(int i=0;i<H;i++)scanf("%s",g[i]);
 int base=0;
 for(int i=0;i<H;i++){
  vector<int> cols;
  for(int j=0;j<W;j++)if(g[i][j]=='#')cols.push_back(j);
  if(cols.empty()){
   if(!started){for(int j=0;j<W;j++)ans[i][j]=0;}
   else{for(int j=0;j<W;j++)ans[i][j]=last[j];}
   continue;
  }
  int k=(int)cols.size();
  for(int j=0;j<=cols[0];j++)ans[i][j]=base+1;
  for(int t=1;t<k;t++)for(int j=cols[t-1]+1;j<=cols[t];j++)ans[i][j]=base+1+t;
  for(int j=cols[k-1]+1;j<W;j++)ans[i][j]=base+k;
  base+=k;
  for(int j=0;j<W;j++)last[j]=ans[i][j];
  if(!started){started=true;for(int r=0;r<i;r++)for(int j=0;j<W;j++)ans[r][j]=ans[i][j];}
 }
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)printf("%d%c",ans[i][j],j==W-1?'\n':' ');
 return 0;}
