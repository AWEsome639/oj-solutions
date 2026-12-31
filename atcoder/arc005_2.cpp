#include <cstdio>
int main(){ int x,y; char w[4]; if(scanf("%d %d %s",&x,&y,w)!=3) return 0;
 char g[9][10]; for(int i=0;i<9;i++) scanf("%s",g[i]);
 int dx=0,dy=0;
 for(int i=0;w[i];i++){ if(w[i]=='R') dx=1; else if(w[i]=='L') dx=-1; else if(w[i]=='U') dy=-1; else if(w[i]=='D') dy=1; }
 char out[6]; int cx=x, cy=y;
 for(int step=0;step<4;step++){
  out[step]=g[cy-1][cx-1];
  int nx=cx+dx, ny=cy+dy;
  if(nx<1||nx>9||ny<1||ny>9){
    if(dx!=0&&dy!=0){ int ox=(nx<1||nx>9), oy=(ny<1||ny>9); if(ox&&oy){dx=-dx;dy=-dy;} else if(ox){dx=-dx;} else {dy=-dy;} }
    else { dx=-dx; dy=-dy; }
    nx=cx+dx; ny=cy+dy;
  }
  cx=nx; cy=ny;
 }
 out[4]=0; printf("%s\n",out); return 0;}
