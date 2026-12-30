#include <cstdio>
#include <algorithm>
using namespace std;
int N, a[6][6];
struct Basis{
  int b[21]; int cnt;
  void init(){ for(int i=0;i<21;i++) b[i]=0; }
  void add(int v){ for(int i=20;i>=0;i--){ if(!(v>>i&1)) continue; if(!b[i]){ b[i]=v; return; } v^=b[i]; } }
  int best(){ int r=0; for(int i=20;i>=0;i--){ int t=r^b[i]; if(t>r) r=t; } return r; }
};
int main(){
  if(scanf("%d",&N)!=1) return 0;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&a[i][j]);
  int ans=0;
  Basis B;
  // vertical splits: columns [0..p],[p+1..q],[q+1..N-1]
  for(int p=0;p<=N-3;p++) for(int q=p+1;q<=N-2;q++){
    int s=0;
    for(int part=0;part<3;part++){
      int c0 = part==0?0:(part==1?p+1:q+1);
      int c1 = part==0?p:(part==1?q:N-1);
      B.init();
      for(int i=0;i<N;i++) for(int j=c0;j<=c1;j++) B.add(a[i][j]);
      s += B.best();
    }
    ans=max(ans,s);
  }
  // horizontal splits
  for(int p=0;p<=N-3;p++) for(int q=p+1;q<=N-2;q++){
    int s=0;
    for(int part=0;part<3;part++){
      int r0 = part==0?0:(part==1?p+1:q+1);
      int r1 = part==0?p:(part==1?q:N-1);
      B.init();
      for(int i=r0;i<=r1;i++) for(int j=0;j<N;j++) B.add(a[i][j]);
      s += B.best();
    }
    ans=max(ans,s);
  }
  printf("%d\n", ans);
  return 0;
}
