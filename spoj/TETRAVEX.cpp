#include <cstdio>
#include <algorithm>
using namespace std;
int t[9][4];
bool used[9];
int g[9];
bool ok(int p){
  if(p%3!=0){ if(t[g[p-1]][1]!=t[g[p]][3]) return false; }
  if(p>=3){ if(t[g[p-3]][2]!=t[g[p]][0]) return false; }
  return true;
}
bool go(int p){
  if(p==9) return true;
  for(int i=0;i<9;i++) if(!used[i]){
    g[p]=i; used[i]=true;
    if(ok(p) && go(p+1)) { used[i]=false; return true; }
    used[i]=false;
  }
  return false;
}
int main(){
  int T;
  if(scanf("%d",&T)!=1) return 0;
  for(int cs=1;cs<=T;cs++){
    for(int i=0;i<9;i++) for(int j=0;j<4;j++) scanf("%d",&t[i][j]);
    for(int i=0;i<9;i++) used[i]=false;
    printf("Case %d: %s\n", cs, go(0)?"YES":"NO");
  }
  return 0;
}
