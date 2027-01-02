#include <bits/stdc++.h>
typedef long long ll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
int sz=1;while(sz<N)sz<<=1;std::vector<ll> seg(2*sz,0);
while(Q--){int c;scanf("%d",&c);
 if(c==1){int p;ll x;scanf("%d %lld",&p,&x);int i=sz+p-1;seg[i]=x;i>>=1;while(i){seg[i]=std::max(seg[2*i],seg[2*i+1]);i>>=1;}}
 else{int l,r;scanf("%d %d",&l,&r);ll res=0;int a=sz+l-1,b=sz+r-1;
  while(a<b){if(a&1)res=std::max(res,seg[a++]);if(b&1)res=std::max(res,seg[--b]);a>>=1;b>>=1;}
  printf("%lld\n",res);}
}
return 0;}
