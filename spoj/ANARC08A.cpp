#include <cstdio>
#include <queue>
#include <cstring>
using namespace std;
int fac[9];
int dist[362880];
// four dials, each 4 cells in clockwise order on the 3x3 board (r*3+c)
int cells[4][4] = {
  {0,1,4,3}, // A: top-left 2x2 cells 1,2,5,4
  {1,2,5,4}, // B: top-right 2x2 cells 2,3,6,5
  {3,4,7,6}, // C: bottom-left 2x2 cells 4,5,8,7
  {4,5,8,7}  // D: bottom-right 2x2 cells 5,6,9,8
};
int rankp(const int*p){
  int r=0;
  for(int i=0;i<9;i++){
    int c=0;
    for(int j=i+1;j<9;j++) if(p[j]<p[i]) c++;
    r += c*fac[8-i];
  }
  return r;
}
void decode(int r,int*cur){
  int used[9]={0,0,0,0,0,0,0,0,0};
  for(int i=0;i<9;i++){
    int f=fac[8-i];
    int d=r/f; r%=f;
    int c=0;
    for(int v=0;v<9;v++) if(!used[v]){ if(c==d){ cur[i]=v; used[v]=1; break; } c++; }
  }
}
int main(){
  fac[0]=1; for(int i=1;i<=8;i++) fac[i]=fac[i-1]*i;
  memset(dist,-1,sizeof(dist));
  int st[9]={0,1,2,3,4,5,6,7,8};
  queue<int> q;
  int r0=rankp(st);
  dist[r0]=0; q.push(r0);
  int cur[9], nx[9];
  while(!q.empty()){
    int r=q.front(); q.pop();
    decode(r,cur);
    for(int dl=0;dl<4;dl++){
      for(int dir=1;dir<=3;dir+=2){
        memcpy(nx,cur,sizeof(nx));
        for(int t=0;t<4;t++) nx[cells[dl][t]] = cur[cells[dl][(t+dir+4)&3]];
        int nr=rankp(nx);
        if(dist[nr]==-1){ dist[nr]=dist[r]+1; q.push(nr); }
      }
    }
  }
  char line[16];
  int idx=0;
  while(scanf("%s",line)==1){
    if(strcmp(line,"0000000000")==0) break;
    idx++;
    int Y=line[0]-'0';
    int p[9];
    for(int i=0;i<9;i++) p[i]=line[i+1]-'0'-1;
    int dd=dist[rankp(p)];
    int res=(dd>=0 && dd<=Y)?dd:-1;
    printf("%d. %d\n", idx, res);
  }
  return 0;
}
