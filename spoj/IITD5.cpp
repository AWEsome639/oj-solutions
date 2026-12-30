#include <cstdio>
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; scanf("%d",&n);
    long long sum=0, mn=-1;
    for(int i=0;i<n;i++){
      long long v; scanf("%lld",&v);
      sum+=v; if(mn<0||v<mn) mn=v;
    }
    long long two = sum+mn;
    printf("%lld.%d\n", two/2, (int)(two%2?5:0));
  }
  return 0;
}
