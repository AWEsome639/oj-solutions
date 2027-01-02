#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,k,m;scanf("%d %d %d",&n,&k,&m);
vector<ll> s(n+1);for(int i=1;i<=n;i++)scanf("%lld",&s[i]);
vector<char> out(n+1,0);for(int i=0;i<m;i++){int d;scanf("%d",&d);out[d]=1;}
vector<pair<ll,int>> v;for(int i=1;i<=n;i++)if(!out[i])v.push_back({-s[i],i});
sort(v.begin(),v.end());int rk=-1;
for(int i=0;i<(int)v.size();i++)if(v[i].second==1){rk=i+1;break;}
printf("%s\n",(rk>0&&rk<=k)?"Yes":"No");return 0;}
