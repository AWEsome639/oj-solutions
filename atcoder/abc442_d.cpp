#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,Q; vector<ll> bit;
void add(int i,ll v){for(;i<=N;i+=i&-i)bit[i]+=v;}
ll sum(int i){ll s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){if(scanf("%d %d",&N,&Q)!=2)return 0;vector<ll>A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);bit.assign(N+1,0);for(int i=1;i<=N;i++)add(i,A[i]);
 string out;out.reserve((size_t)Q*8);
 for(int q=0;q<Q;q++){int t;scanf("%d",&t);if(t==1){int x;scanf("%d",&x);ll a=A[x],b=A[x+1];if(a!=b){add(x,b-a);add(x+1,a-b);A[x]=b;A[x+1]=a;}}
  else{int l,r;scanf("%d %d",&l,&r);ll s=sum(r)-sum(l-1);out+=to_string(s);out+='\n';}}
 fputs(out.c_str(),stdout);return 0;}
