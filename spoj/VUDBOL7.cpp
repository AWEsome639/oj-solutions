#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
  long long fib[50]; fib[0]=0; fib[1]=1; int fn=2;
  while(fib[fn-1]<=10000000LL){ fib[fn]=fib[fn-1]+fib[fn-2]; fn++; }
  int N;
  while(scanf("%d",&N)==1 && N>0){
    vector<int> v(N);
    for(int i=0;i<N;i++){
      long long x; scanf("%lld",&x);
      int best=0;
      for(int k=0;k<fn;k++){
        long long d = x>fib[k]? x-fib[k] : fib[k]-x;
        long long db = x>fib[best]? x-fib[best] : fib[best]-x;
        if(d<db || (d==db && fib[k]>fib[best])) best=k;
      }
      v[i]=(int)fib[best];
    }
    sort(v.begin(), v.end());
    for(int i=0;i<N;i++){ if(i) printf(" "); printf("%d", v[i]); }
    printf("\n");
  }
  return 0;
}
