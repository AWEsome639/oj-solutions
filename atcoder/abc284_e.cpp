#include <bits/stdc++.h>
using namespace std;
vector<int> g[200005];
char vis[200005];
int main(){int N,M;scanf("%d %d",&N,&M);
for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);g[u].push_back(v);g[v].push_back(u);}
const long long CAP=1000000;
long long cnt=1;vis[1]=1;
vector<pair<int,int>> st;st.push_back({1,0});
while(!st.empty()&&cnt<CAP){
 int v=st.back().first;
 if(st.back().second==(int)g[v].size()){vis[v]=0;st.pop_back();continue;}
 int w=g[v][st.back().second++];
 if(vis[w])continue;
 cnt++;if(cnt>=CAP)break;
 vis[w]=1;st.push_back({w,0});}
printf("%lld\n",cnt>CAP?CAP:cnt);return 0;}
