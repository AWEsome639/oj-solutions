#include <bits/stdc++.h>
typedef long long ll;
int main(){ll L,R;if(scanf("%lld %lld",&L,&R)!=2)return 0;
int lim=(int)sqrtl((long double)R)+2;
std::vector<bool> small(lim+1,true);
small[0]=small[1]=false;
for(int i=2;(ll)i*i<=lim;i++)if(small[i])for(int j=i*i;j<=lim;j+=i)small[j]=false;
std::vector<int> primes;
for(int i=2;i<=lim;i++)if(small[i])primes.push_back(i);
ll len=R-L+1;
std::vector<bool> seg((size_t)len,true);
if(L<=1){for(ll v=L;v<=1&&v<=R;v++)seg[v-L]=false;}
for(int p:primes){ll st=std::max((ll)p*p,((L+p-1)/p)*p);for(ll v=st;v<=R;v+=p)seg[v-L]=false;}
ll cnt=0;for(ll i=0;i<len;i++)if(seg[i])cnt++;
printf("%lld\n",cnt);return 0;}
