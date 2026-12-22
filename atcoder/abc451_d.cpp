#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll> pw;vector<int> plen;vector<ll> vals;ll p10[11];
void dfs(ll cur,int len){
 for(size_t i=0;i<pw.size();i++){int L=plen[i];if(len+L>9)continue;ll nv=cur*p10[L]+pw[i];vals.push_back(nv);dfs(nv,len+L);}
}
int main(){p10[0]=1;for(int i=1;i<=10;i++)p10[i]=p10[i-1]*10;
 ll v=1;while(v<=1000000000LL){ll t=v;int L=0;while(t){L++;t/=10;}pw.push_back(v);plen.push_back(L);v*=2;}
 vals.reserve(2000000);dfs(0,0);sort(vals.begin(),vals.end());vals.erase(unique(vals.begin(),vals.end()),vals.end());
 ll N;if(scanf("%lld",&N)!=1)return 0;printf("%lld\n",vals[N-1]);return 0;}
