#include <cstdio>
#include <deque>
#include <cstring>
struct C{int r,c;};
int main(){while(true){int n;if(scanf("%d",&n)!=1)return 0;if(n==0)break;static char s[256];if(scanf("%s",s)!=1)return 0;
 std::deque<C> w;static bool body[64][64];memset(body,0,sizeof(body));
 for(int c=11;c<=30;c++){w.push_back({25,c});body[25][c]=true;}
 const char*ans=nullptr;int step=0;
 int dr[128]={0},dc[128]={0};dr['S']=1;dr['N']=-1;dc['E']=1;dc['W']=-1;
 for(int i=0;i<n;i++){char d=s[i];C h=w.front();C nh{h.r+dr[(int)d],h.c+dc[(int)d]};
  step=i+1;
  if(nh.r<1||nh.r>50||nh.c<1||nh.c>50){printf("The worm ran off the board on move %d.\n",step);ans="";break;}
  C tl=w.back();
  bool hit=body[nh.r][nh.c]&&!(nh.r==tl.r&&nh.c==tl.c);
  if(hit){printf("The worm ran into itself on move %d.\n",step);ans="";break;}
  body[tl.r][tl.c]=false;w.pop_back();body[nh.r][nh.c]=true;w.push_front(nh);}
 if(!ans)printf("The worm successfully made all %d moves.\n",n);}
return 0;}
