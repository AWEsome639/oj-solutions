#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 std::vector<int> C(N);for(int i=0;i<N;i++)scanf("%d",&C[i]);
 std::vector<int> left(N,-1),right(N,-1);
 int p1=-1,c1=-1,p2=-1,c2=-1;
 for(int i=0;i<N;i++){
  int best=-1;
  if(p1>=0){ if(c1!=C[i])best=p1; else best=p2; }
  left[i]=best;
  if(C[i]==c1){ p1=i; }
  else if(C[i]==c2){ int np=i,nc=c2; int op=p1,oc=c1; p1=np;c1=nc; p2=op;c2=oc; }
  else { p2=p1;c2=c1;p1=i;c1=C[i]; }
 }
 p1=-1;c1=-1;p2=-1;c2=-1;
 for(int i=N-1;i>=0;i--){
  int best=-1;
  if(p1>=0){ if(c1!=C[i])best=p1; else best=p2; }
  right[i]=best;
  if(C[i]==c1){ p1=i; }
  else if(C[i]==c2){ int np=i,nc=c2; int op=p1,oc=c1; p1=np;c1=nc; p2=op;c2=oc; }
  else { p2=p1;c2=c1;p1=i;c1=C[i]; }
 }
 for(int i=0;i<N;i++){
  int best=1<<30;
  if(left[i]>=0)best=std::min(best,i-left[i]);
  if(right[i]>=0)best=std::min(best,right[i]-i);
  printf("%d",best);if(i+1<N)printf(" ");
 }
 printf("\n");return 0;}
