#include <cstdio>
int main(){
  int N; scanf("%d",&N);
  long long c1=0,c10=0,c100=0;
  for(int i=0;i<N;i++){
    long long a; scanf("%lld",&a);
    long long pay = ((a+999)/1000)*1000;
    long long ch = pay - a;
    c100 += ch/100; ch%=100;
    c10 += ch/10; ch%=10;
    c1 += ch;
  }
  printf("%lld %lld %lld\n",c1,c10,c100);
  return 0;
}
