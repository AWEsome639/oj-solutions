#include <cstdio>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;
char pin[50005][6];
int main(){
  int N,D; if(scanf("%d %d",&N,&D)!=2) return 0;
  for(int i=0;i<N;i++) scanf("%4s", pin[i]);
  long long g[16]={0};
  for(int mask=0; mask<16; mask++){
    unordered_map<int,long long> cnt;
    cnt.reserve(N*2);
    for(int i=0;i<N;i++){
      int h=0;
      for(int b=0;b<4;b++) if(mask&(1<<b)) h = h*257 + (unsigned char)pin[i][b];
      cnt[h]++;
    }
    long long tot=0;
    for(auto &kv : cnt) tot += kv.second*(kv.second-1)/2;
    g[mask]=tot;
  }
  long long f[16];
  for(int m=0;m<16;m++) f[m]=g[m];
  for(int b=0;b<4;b++) for(int m=0;m<16;m++) if(!(m&(1<<b))) f[m]-=f[m|(1<<b)];
  long long ans=0;
  for(int m=0;m<16;m++) if(__builtin_popcount(m)==4-D) ans+=f[m];
  printf("%lld\n", ans);
  return 0;
}
