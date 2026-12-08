#include <cstdio>
#include <queue>
#include <vector>
#include <string>
#include <algorithm>
int main(){int k,m;if(scanf("%d %d",&k,&m)!=2)return 0;
if(m==1){printf("1\n");return 0;}
std::vector<int> par(m,-2),dig(m,0);
std::queue<int> q;
for(int d=1;d<k&&d<=9;d++){int r=d%m;if(par[r]==-2){par[r]=-1;dig[r]=d;q.push(r);}}
while(!q.empty()){int u=q.front();q.pop();if(u==0)break;
 for(int d=0;d<k&&d<=9;d++){int v=(int)(((long long)u*10+d)%m);if(par[v]==-2){par[v]=u;dig[v]=d;q.push(v);}}}
if(par[0]==-2){printf("0\n");return 0;}
std::string s;int cur=0;while(cur!=-1){s.push_back('0'+dig[cur]);cur=par[cur];}
std::reverse(s.begin(),s.end());printf("%s\n",s.c_str());return 0;}
