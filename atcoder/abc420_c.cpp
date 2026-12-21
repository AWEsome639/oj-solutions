#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<ll>A(N+1),B(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);for(int i=1;i<=N;i++)scanf("%lld",&B[i]);ll s=0;for(int i=1;i<=N;i++)s+=min(A[i],B[i]);
 while(Q--){char c[4];int x;ll v;scanf("%s %d %lld",c,&x,&v);s-=min(A[x],B[x]);if(c[0]=='A')A[x]=v;else B[x]=v;s+=min(A[x],B[x]);printf("%lld\n",s);}return 0;}
