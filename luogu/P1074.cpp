#include <cstdio>
#include <cstring>
#include <algorithm>
static int g[9][9];static int rowM[9],colM[9],blkM[9];static int best=-1;static int zeros=0;
static int blk(int r,int c){return (r/3)*3+c/3;}
static int weight(int r,int c){int d=std::min(std::min(r,8-r),std::min(c,8-c));return 6+d;}
static void dfs(int left,int score){
 if(left==0){if(score>best)best=score;return;}
 int br=-1,bc=-1,bcnt=99,bmask=0;
 for(int r=0;r<9;r++)for(int c=0;c<9;c++)if(g[r][c]==0){
  int m=~(rowM[r]|colM[c]|blkM[blk(r,c)])&0x1FF;int cnt=__builtin_popcount(m);
  if(cnt<bcnt){bcnt=cnt;br=r;bc=c;bmask=m;if(cnt<=1)goto chosen;}}
 chosen:
 if(br<0)return;
 if(bcnt==0)return;
 for(int d=1;d<=9;d++){if(!(bmask>>(d-1)&1))continue;
  int b=blk(br,bc);g[br][bc]=d;rowM[br]|=1<<(d-1);colM[bc]|=1<<(d-1);blkM[b]|=1<<(d-1);
  dfs(left-1,score+d*weight(br,bc));
  g[br][bc]=0;rowM[br]^=1<<(d-1);colM[bc]^=1<<(d-1);blkM[b]^=1<<(d-1);}}
int main(){memset(rowM,0,sizeof(rowM));memset(colM,0,sizeof(colM));memset(blkM,0,sizeof(blkM));
int base=0;zeros=0;
for(int r=0;r<9;r++)for(int c=0;c<9;c++){if(scanf("%d",&g[r][c])!=1)return 0;
 if(g[r][c]){int d=g[r][c];rowM[r]|=1<<(d-1);colM[c]|=1<<(d-1);blkM[blk(r,c)]|=1<<(d-1);base+=d*weight(r,c);}
 else zeros++;}
dfs(zeros,base);
printf("%d\n",best);return 0;}
