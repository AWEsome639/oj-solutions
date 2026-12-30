#include <cstdio>
#include <vector>
int main(){
  int M,D; scanf("%d %d",&M,&D);
  char s[205]; scanf("%s",s);
  std::vector<int> g;
  for(int i=0;i<M;i++) if(s[i]=='G') g.push_back(i);
  int ans=0;
  for(int i=0;i<M;i++){
    bool cov=false;
    for(int x:g){ int d=x-i; if(d<0)d=-d; if(d<=D){cov=true;break;} }
    if(!cov) ans++;
  }
  printf("%d\n",ans);
  return 0;
}
