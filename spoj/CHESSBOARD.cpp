#include <cstdio>
#include <algorithm>
using namespace std;
static int a[505][505];
static long long pw[505][505],pb[505][505];
int main(){
 int N,Q,i,j,x1,y1,x2,y2;
 scanf("%d",&N);
 for(i=1;i<=N;i++) for(j=1;j<=N;j++) scanf("%d",&a[i][j]);
 for(i=1;i<=N;i++) for(j=1;j<=N;j++){
  pw[i][j]=pw[i-1][j]+pw[i][j-1]-pw[i-1][j-1];
  pb[i][j]=pb[i-1][j]+pb[i][j-1]-pb[i-1][j-1];
  if(((i+j)&1)==0) pw[i][j]+=a[i][j]; else pb[i][j]+=a[i][j];
 }
 scanf("%d",&Q);
 while(Q--){
  scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
  long long w=pw[x2][y2]-pw[x1-1][y2]-pw[x2][y1-1]+pw[x1-1][y1-1];
  long long b=pb[x2][y2]-pb[x1-1][y2]-pb[x2][y1-1]+pb[x1-1][y1-1];
  long long d=w-b; if(d<0)d=-d;
  printf("%lld\n",d);
 }
 return 0;
}
