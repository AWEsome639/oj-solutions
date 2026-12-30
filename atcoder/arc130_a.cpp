#include <cstdio>
int main(){
  int N; scanf("%d",&N);
  char s[300005]; scanf("%s",s);
  long long ans=0,run=1;
  for(int i=1;i<N;i++){
    if(s[i]==s[i-1]) run++;
    else { ans += run*(run-1)/2; run=1; }
  }
  ans += run*(run-1)/2;
  printf("%lld\n",ans);
  return 0;
}
