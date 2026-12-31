#include <bits/stdc++.h>
using namespace std;
int main(){int R,C,K;scanf("%d %d %d",&R,&C,&K);
 vector<vector<long long>>val(R,vector<long long>(C,0));
 for(int i=0;i<K;i++){int r,c;long long v;scanf("%d %d %lld",&r,&c,&v);val[r-1][c-1]=v;}
 const long long NEG=(long long)-1e18;
 vector<long long>prev(C,0);
 for(int i=0;i<R;i++){
  vector<array<long long,4>>cur(C);
  for(int j=0;j<C;j++)for(int k=0;k<4;k++)cur[j][k]=NEG;
  for(int j=0;j<C;j++){
   for(int k=0;k<4;k++){
    long long best=NEG;
    if(k==0)best=prev[j];
    if(j>0&&cur[j-1][k]>best)best=cur[j-1][k];
    cur[j][k]=best;
    if(val[i][j]>0&&k>=1){long long base=(k-1==0?prev[j]:NEG);if(j>0&&cur[j-1][k-1]>base)base=cur[j-1][k-1];
     if(base>NEG/2&&base+val[i][j]>cur[j][k])cur[j][k]=base+val[i][j];}
   }
  }
  for(int j=0;j<C;j++){long long b=NEG;for(int k=0;k<4;k++)if(cur[j][k]>b)b=cur[j][k];prev[j]=b;}
 }
 printf("%lld\n",prev[C-1]);
 return 0;}
