#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <cstring>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<std::string> w(n);for(int i=0;i<n;i++){static char b[32];scanf("%s",b);w[i]=b;}
std::vector<std::vector<std::pair<std::string,int>>> g(26);
int in[26]={0},out[26]={0};
for(int i=0;i<n;i++){int a=w[i].front()-'a',b=w[i].back()-'a';g[a].push_back({w[i],b});out[a]++;in[b]++;}
int start=-1,plus=0,minus=0;
for(int i=0;i<26;i++){int d=out[i]-in[i];if(d==1)plus++;else if(d==-1)minus++;}
if(!((plus==0&&minus==0)||(plus==1&&minus==1))){printf("***\n");return 0;}
if(plus==1){for(int i=0;i<26;i++)if(out[i]-in[i]==1){start=i;break;}}
else{for(int i=0;i<26;i++)if(out[i]>0){start=i;break;}}
for(int i=0;i<26;i++)std::sort(g[i].begin(),g[i].end());
std::vector<std::string> path;std::vector<int> st;st.push_back(start);
while(!st.empty()){int u=st.back();
 if(g[u].empty()){st.pop_back();}
 else{auto e=g[u].front();g[u].erase(g[u].begin());st.push_back(e.second);path.push_back(e.first);}}
if((int)path.size()!=n){printf("***\n");return 0;}
printf("%s",path[0].c_str());
for(int i=1;i<n;i++)printf(".%s",path[i].c_str());
printf("\n");return 0;}
