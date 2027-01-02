#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;scanf("%d %d",&n,&m);vector<int> p(m);
for(int j=0;j<m;j++)scanf("%d",&p[j]);
vector<ll> sc(n,0);
for(int i=0;i<n;i++){char buf[200005];scanf("%s",buf);string s=buf;ll t=0;for(int j=0;j<m;j++)if(s[j]=='o')t+=p[j];sc[i]=t;}
map<ll,int> rk;vector<ll> sorted(sc);sort(sorted.rbegin(),sorted.rend());
int prev=-1;int rank=0;
for(int i=0;i<n;i++){if(i>0&&sorted[i]==sorted[i-1])continue;rk[sorted[i]]=i+1;}
for(int i=0;i<n;i++)printf("%d\n",rk[sc[i]]);return 0;}
