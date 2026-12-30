#include <cstdio>
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  int pos[100]; char ch[100];
  while(T--){
    for(int i=0;i<99;i++) scanf("%d %c",&pos[i],&ch[i]);
    char want=0; bool ok=true;
    for(int i=0;i<99;i++){
      int p=pos[i];
      if(p%9==0 && p<=81 && p>=9){
        if(!want) want=ch[i];
        else if(want!=ch[i]) ok=false;
      }
    }
    printf(ok?"YES\n":"NO\n");
  }
  return 0;
}
