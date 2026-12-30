#include <cstdio>
#include <string>
#include <vector>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;std::vector<std::string>S(n);char buf[64];
for(int i=0;i<n;i++){scanf("%s",buf);S[i]=buf;}
std::vector<long long>v(n,0);
for(int j=0;j<m;j++){scanf("%s",buf);std::string t=buf;int exact=-1,cand=-1,cntc=0;
for(int i=0;i<n;i++){if(S[i]==t){exact=i;break;} }
if(exact>=0){v[exact]++;continue;}
for(int i=0;i<n;i++){if(S[i].size()!=t.size())continue;int diff=0;
for(size_t k=0;k<t.size()&&diff<2;k++)if(S[i][k]!=t[k])diff++;
if(diff==1){cand=i;cntc++;}}
if(cntc==1)v[cand]++;}
for(int i=0;i<n;i++)printf("%lld\n",v[i]);return 0;}
