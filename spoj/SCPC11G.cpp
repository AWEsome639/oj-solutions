#include <cstdio>
int main(){
  int N,S;
  while(scanf("%d %d",&N,&S)==2){
    // A = sum_{k=0}^{min(S-1,N)} C(N,k) 2^{N-k} ; B = sum_{k=0}^{min(S,N)} ...
    long double A=0,B=0;
    long double C=1; // C(N,0)
    double p2 = 1.0; // 2^N
    for(int i=0;i<N;i++) p2*=2.0;
    long double pw = (long double)p2;
    for(int k=0;k<=N;k++){
      if(k>0){ C = C*(N-k+1)/k; pw /= 2.0L; }
      long double term = C*pw;
      if(k<=S) B += term;
      if(k<=S-1) A += term;
    }
    long double ans = (B==0)? 0.0L : 100.0L*A/B;
    printf("%.5Lf\n", ans);
  }
  return 0;
}
