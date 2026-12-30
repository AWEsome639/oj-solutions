#include <cstdio>
int main(){
  int n; scanf("%d",&n);
  char g[105][12];
  for(int i=0;i<n;i++) scanf("%s",g[i]);
  int ans=0;
  for(int j=0;j<9;j++) for(int i=0;i<n;i++){
    if(g[i][j]=='.') continue;
    if(g[i][j]=='x') ans++;
    else { if(i==0||g[i-1][j]!='o') ans++; }
  }
  printf("%d\n",ans);
}
