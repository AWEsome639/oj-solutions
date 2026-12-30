#include <cstdio>
#include <bitset>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  const int OFF=20000;
  while(T--){
    int N; scanf("%d",&N);
    int cnt[105]={0};
    int vals[105]; int m=0;
    bool dup=false;
    for(int i=0;i<N;i++){ int v; scanf("%d",&v); if(v<1) v=1; if(v>99) v=99; if(++cnt[v]>1) dup=true; vals[m++ < 105 ? (m-1) : 104]=v; }
    if(dup){ printf("YES\n"); continue; }
    bitset<40005> dp; dp[OFF]=1;
    bool ok=false;
    for(int i=0;i<N && i<105 && !ok;i++){
      int v=vals[i];
      if(OFF-v>=0 && dp.test(OFF-v)){ ok=true; break; }
      dp = dp | (dp<<v) | (dp>>v);
    }
    printf(ok?"YES\n":"NO\n");
  }
  return 0;
}
