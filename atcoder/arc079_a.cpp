#include <cstdio>
bool from1[200005], toN[200005];
int main(){
  int n,m; scanf("%d %d",&n,&m);
  for(int i=0;i<m;i++){
    int a,b; scanf("%d %d",&a,&b);
    if(a==1) from1[b]=true;
    if(b==1) from1[a]=true;
    if(a==n) toN[b]=true;
    if(b==n) toN[a]=true;
  }
  bool ok=false;
  for(int i=1;i<=n;i++) if(from1[i]&&toN[i]) ok=true;
  printf("%s\n", ok?"POSSIBLE":"IMPOSSIBLE");
}
