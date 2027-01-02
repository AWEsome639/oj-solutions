#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m,k,q;scanf("%d %d %d %d",&n,&m,&k,&q);
vector<pair<int,ll>> it(n);for(int i=0;i<n;i++){ll v;int c;scanf("%lld %d",&v,&c);it[i]={c,v};}
vector<char> ok(m+1,0);for(int i=0;i<q;i++){int s;scanf("%d",&s);ok[s]=1;}
vector<ll> a;for(auto&p:it)if(ok[p.first])a.push_back(p.second);
sort(a.rbegin(),a.rend());ll tot=0;for(int i=0;i<min((int)a.size(),k);i++)tot+=a[i];
printf("%lld\n",tot);return 0;}
