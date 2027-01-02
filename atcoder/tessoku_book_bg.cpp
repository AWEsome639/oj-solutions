#include <bits/stdc++.h>
typedef long long ll;
int N;ll bit[100005];
void add(int i,ll v){for(;i<=N;i+=i&-i)bit[i]+=v;}
ll sum(int i){ll s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){int Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
while(Q--){int c;scanf("%d",&c);
 if(c==1){int p;ll x;scanf("%d %lld",&p,&x);ll cur=(sum(p)-sum(p-1));add(p,x-cur);}
 else{int l,r;scanf("%d %d",&l,&r);printf("%lld\n",sum(r-1)-sum(l-1));}
}
return 0;}
