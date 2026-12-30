#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cstdlib>
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  char buf[1000006];
  while(T--){
    scanf("%s", buf);
    long long K; scanf("%lld",&K);
    int n=(int)strlen(buf);
    std::vector<int> pi(n,0);
    for(int i=1;i<n;i++){
      int j=pi[i-1];
      while(j>0 && buf[i]!=buf[j]) j=pi[j-1];
      if(buf[i]==buf[j]) j++;
      pi[i]=j;
    }
    int per = n - pi[n-1];
    long long ans = (long long)n + (K-1)*(long long)per;
    printf("%lld\n", ans);
  }
  return 0;
}
