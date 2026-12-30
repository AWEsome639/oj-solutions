#include <cstdio>
#include <vector>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; scanf("%d",&n);
    vector<int> cnt(n+2,0);
    for(int i=0;i<n;i++){ int v; scanf("%d",&v); if(v>=0&&v<=n+1) cnt[v]++; }
    int ans=-1, found=0;
    for(int d=0; d<=n; d++){
      int c1 = (d-1>=0)? cnt[d-1] : 0;
      int c2 = cnt[d];
      if(c1==d && c2==n-d){ ans=d; found++; }
    }
    if(found!=1) printf("-1\n"); else printf("%d\n", ans);
  }
  return 0;
}
