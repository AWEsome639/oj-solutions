#include <cstdio>
#include <vector>
using namespace std;
int n,k; int pr[16][25]; int matchL[16]; bool used[16];
bool tryk(int u){
  for(int v=0;v<n;v++){
    if(u==v||used[v]) continue;
    bool ok=true;
    for(int j=0;j<k;j++) if(!(pr[u][j]<pr[v][j])){ ok=false; break; }
    if(!ok) continue;
    used[v]=true;
    if(matchL[v]==-1||tryk(matchL[v])){ matchL[v]=u; return true; }
  }
  return false;
}
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  for(int tc=1;tc<=T;tc++){
    scanf("%d %d",&n,&k);
    for(int i=0;i<n;i++) for(int j=0;j<k;j++) scanf("%d",&pr[i][j]);
    for(int v=0;v<n;v++) matchL[v]=-1;
    int mm=0;
    for(int u=0;u<n;u++){
      for(int v=0;v<n;v++) used[v]=false;
      if(tryk(u)) mm++;
    }
    printf("Case #%d: %d\n",tc,n-mm);
  }
  return 0;
}
