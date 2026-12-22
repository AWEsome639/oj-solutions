#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll MODL;
pair<ll,ll> pwrep(ll l){ // (10^l mod MODL, repunit(l) mod MODL)
 if(l==0)return make_pair(1LL,0LL);
 if(l&1){pair<ll,ll> q=pwrep(l-1);return make_pair(q.first*10%MODL,(q.second*10+1)%MODL);}
 pair<ll,ll> h=pwrep(l/2);
 ll p=h.first*h.first%MODL;
 ll r=h.second*((h.first+1)%MODL)%MODL;
 return make_pair(p,r);
}
int main(){int K;ll M;if(scanf("%d %lld",&K,&M)!=2)return 0;MODL=M*10007LL;ll cur=0;
 for(int i=0;i<K;i++){int c;ll l;scanf("%d %lld",&c,&l);pair<ll,ll> pr=pwrep(l);cur=(cur*pr.first+(ll)c*pr.second)%MODL;}
 ll R=cur%M;ll q=(cur-R)/M;printf("%lld\n",q);return 0;}
