#include <cstdio>
int main(){
  long long N,M,L,P,Q,R; scanf("%lld %lld %lld %lld %lld %lld",&N,&M,&L,&P,&Q,&R);
  long long d[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
  long long box[3]={N,M,L}, item[3]={P,Q,R};
  long long best=0;
  for(int k=0;k<6;k++){
    long long cur=1;
    for(int i=0;i<3;i++) cur *= box[i]/item[d[k][i]];
    if(cur>best) best=cur;
  }
  printf("%lld\n",best);
}
