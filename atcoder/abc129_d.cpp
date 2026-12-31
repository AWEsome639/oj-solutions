#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2)return 0;
std::vector<std::vector<char>> g(h,std::vector<char>(w));
for(int i=0;i<h;i++){char buf[2005];scanf("%s",buf);for(int j=0;j<w;j++)g[i][j]=buf[j];}
std::vector<std::vector<int>> r(h,std::vector<int>(w,0)),c(h,std::vector<int>(w,0));
for(int i=0;i<h;i++){int j=0;while(j<w){if(g[i][j]=='#'){j++;continue;}int s=j;while(j<w&&g[i][j]=='.')j++;for(int k=s;k<j;k++)r[i][k]=j-s;}}
for(int j=0;j<w;j++){int i=0;while(i<h){if(g[i][j]=='#'){i++;continue;}int s=i;while(i<h&&g[i][j]=='.')i++;for(int k=s;k<i;k++)c[k][j]=i-s;}}
int ans=0;
for(int i=0;i<h;i++)for(int j=0;j<w;j++)if(g[i][j]=='.')ans=std::max(ans,r[i][j]+c[i][j]-1);
printf("%d\n",ans);return 0;}
