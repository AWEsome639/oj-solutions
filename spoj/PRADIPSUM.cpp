#include <cstdio>
int main(){
  long long a,b;
  while(scanf("%lld %lld",&a,&b)==2){
    long long lo=a, hi=b;
    if(lo>hi){ long long t=lo; lo=hi; hi=t; }
    long long cnt = hi-lo+1;
    long long s = (lo+hi)*cnt/2;
    printf("%lld\n", s);
  }
  return 0;
}
