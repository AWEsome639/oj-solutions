#include <cstdio>
#include <vector>
int main(){int n,q;if(scanf("%d %d",&n,&q)!=2)return 0;
int sz=1;while(sz<n)sz<<=1;
std::vector<long long> t(2*sz,0);
for(int i=0;i<n;i++)scanf("%lld",&t[sz+i]);
for(int i=sz-1;i>=1;i--)t[i]=t[2*i]^t[2*i+1];
for(int i=0;i<q;i++){int ty;long long x,y;scanf("%d %lld %lld",&ty,&x,&y);
  if(ty==1){int p=sz+(int)x-1;t[p]^=y;p>>=1;while(p){t[p]=t[2*p]^t[2*p+1];p>>=1;}}
  else{int l=sz+(int)x-1,r=sz+(int)y;long long res=0;
    while(l<r){if(l&1)res^=t[l++];if(r&1)res^=t[--r];l>>=1;r>>=1;}
    printf("%lld\n",res);}
}
return 0;}
