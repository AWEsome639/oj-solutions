#include <cstdio>
#include <vector>
#include <deque>
using namespace std;
int A[505][505];
int dist_[505][505][2];
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&A[i][j]);
  if(N==1){ printf("1\n"); return 0; }
  for(int i=0;i<N;i++) for(int j=0;j<N;j++){ dist_[i][j][0]=-1; dist_[i][j][1]=-1; }
  deque<int> q;
  dist_[0][0][1]=0; q.push_back(((0*500+0)<<1)|1);
  int dx[4]={0,0,1,-1}, dy[4]={1,-1,0,0};
  while(!q.empty()){
    int s=q.front(); q.pop_front();
    int p=s&1, t=s>>1, i=t/500, j=t%500;
    int d=dist_[i][j][p];
    for(int k=0;k<4;k++){
      int ni=i+dx[k], nj=j+dy[k];
      if(ni<0||nj<0||ni>=N||nj>=N) continue;
      if(p==1){ if(!(A[ni][nj]<A[i][j])) continue; }
      else { if(!(A[ni][nj]>A[i][j])) continue; }
      int np=1-p;
      if(dist_[ni][nj][np]!=-1) continue;
      dist_[ni][nj][np]=d+1;
      q.push_back(((ni*500+nj)<<1)|np);
    }
  }
  int b=-1;
  for(int p=0;p<2;p++){ int d=dist_[N-1][N-1][p]; if(d!=-1 && (b==-1||d<b)) b=d; }
  printf("%d\n", b==-1?-1:b+1);
  return 0;
}
