#include <cstdio>
#include <vector>
#include <string>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2) return 0;
 std::vector<std::string> g(h);
 for(int i=0;i<h;i++){char buf[128];scanf("%s",buf);g[i]=buf;}
 long long c=0;
 for(int i=0;i<h;i++)for(int j=0;j<w;j++){
  if(g[i][j]!='.') continue;
  if(i+1<h&&g[i+1][j]=='.') c++;
  if(j+1<w&&g[i][j+1]=='.') c++;
 }
 printf("%lld\n",c);}
