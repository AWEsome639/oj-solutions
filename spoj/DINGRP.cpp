#include <cstdio>
int N,K;
char s[105];
int col[105];
static int memo[102][102][103][3];
const int INF=1000000;
int F(int l,int r,int cnt,int c){
  if(l>r){ if(cnt==0) return 0; return cnt>=K?1:INF; }
  int &res=memo[l][r][cnt][c];
  if(res!=-2) return res;
  res=INF;
  if(c<2 && col[l]==c){
    res=F(l+1,r,cnt+1,c);
  } else {
    if(cnt>=K){
      int sub=F(l,r,0,2);
      if(sub<INF) res=1+sub;
    }
    if(cnt==0){
      int sub=F(l+1,r,1,col[l]);
      if(sub<res) res=sub;
    }
    if(c<2){
      // remove inner block [l..m] then resume with pending c
      for(int m=l;m<=r;m++){
        if(m==r || col[m+1]==c){
          int sub=F(l,m,0,2);
          if(sub>=INF) continue;
          int sub2=F(m+1,r,cnt,c);
          if(sub2>=INF) continue;
          if(sub+sub2<res) res=sub+sub2;
        }
      }
    }
  }
  return res;
}
int main(){
  if(scanf("%d %d",&N,&K)!=2) return 0;
  scanf("%s", s);
  for(int i=0;i<N;i++) col[i]=(s[i]=='G')?0:1;
  for(int l=0;l<=N;l++) for(int r=0;r<=N;r++) for(int c0=0;c0<=N;c0++) for(int c=0;c<3;c++) memo[l][r][c0][c]=-2;
  int ans=F(0,N-1,0,2);
  printf("%d\n", ans>=INF? -1 : ans);
  return 0;
}
