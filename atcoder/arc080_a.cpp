#include <cstdio>
int main(){
  int n; scanf("%d",&n);
  int c4=0,c2=0,c1=0;
  for(int i=0;i<n;i++){
    long long x; scanf("%lld",&x);
    if(x%4==0) c4++; else if(x%2==0) c2++; else c1++;
  }
  bool ok = (c2==0) ? (c4>=c1-1) : (c4>=c1);
  printf("%s\n", ok?"Yes":"No");
}
