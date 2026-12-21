#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M,K;scanf("%d %d %d",&N,&M,&K);vector<ll>H(N),B(M);for(int i=0;i<N;i++)scanf("%lld",&H[i]);for(int i=0;i<M;i++)scanf("%lld",&B[i]);sort(H.begin(),H.end());sort(B.begin(),B.end());bool ok=true;for(int i=0;i<K;i++)if(H[i]>B[M-K+i])ok=false;printf("%s\n",ok?"Yes":"No");return 0;}
